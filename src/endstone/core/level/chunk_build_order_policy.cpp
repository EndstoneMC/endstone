// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "endstone/core/level/chunk_build_order_policy.h"

#include <emmintrin.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>

namespace endstone::core {

namespace {
constexpr auto NoPriority = std::numeric_limits<std::int32_t>::max();
constexpr auto MinLookLengthSquared = std::numeric_limits<float>::epsilon() * std::numeric_limits<float>::epsilon();
constexpr auto MinNormalizeLength = 0.0001F;
constexpr int CellShift = 4;
constexpr std::size_t MinIndexedPlayers = 64;
constexpr std::int64_t MaxIndexedCells = 1 << 16;
constexpr std::int64_t MaxPrunedDistance = 32767;

std::mutex policies_mutex;
std::vector<EndstoneChunkBuildOrderPolicy *> policies;

std::int32_t wrappingSubtract(std::int32_t a, std::int32_t b)
{
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

__m128i multiplyLow(__m128i a, __m128i b)
{
    const auto even = _mm_mul_epu32(a, b);
    const auto odd = _mm_mul_epu32(_mm_srli_epi64(a, 32), _mm_srli_epi64(b, 32));
    return _mm_unpacklo_epi32(_mm_shuffle_epi32(even, _MM_SHUFFLE(0, 0, 2, 0)),
                              _mm_shuffle_epi32(odd, _MM_SHUFFLE(0, 0, 2, 0)));
}

__m128 blend(__m128 mask, __m128 if_true, __m128 if_false)
{
    return _mm_or_ps(_mm_and_ps(mask, if_true), _mm_andnot_ps(mask, if_false));
}

std::int64_t unbeatableDistanceSquared(std::int32_t priority)
{
    if (priority == NoPriority) {
        return std::numeric_limits<std::int64_t>::max();
    }
    const auto bound = std::max<std::int64_t>(std::int64_t{priority} + 1, 0);
    return 17 * bound * bound;
}

}  // namespace

std::int32_t EndstoneChunkBuildOrderPolicy::Influence::getPriority(const ChunkPos &cp) const
{
    switch (type) {
    case HintType::Player: {
        const PlayerInfluence player(*this);
        return getPlayersPriority({&player, 1}, cp);
    }
    case HintType::TickingAreaBox:
    case HintType::TickingAreaCircle: {
        const auto dx = wrappingSubtract(cp.x, position.x);
        if (dx < 0 || static_cast<float>(dx) > parameter.x) {
            return NoPriority;
        }
        const auto dz = wrappingSubtract(cp.z, position.z);
        if (dz < 0 || static_cast<float>(dz) > parameter.z) {
            return NoPriority;
        }
        const auto priority = static_cast<std::int32_t>(-parameter.y);
        if (type == HintType::TickingAreaBox) {
            return priority;
        }
        const auto radius = parameter.x * 0.5F;
        const auto from_center_x = static_cast<float>(dx) - radius;
        const auto from_center_z = static_cast<float>(dz) - radius;
        const auto outside = from_center_x * from_center_x + from_center_z * from_center_z > radius * radius;
        return priority + (outside ? 1 : 0);
    }
    default:
        return 0;
    }
}

EndstoneChunkBuildOrderPolicy::PlayerInfluence::PlayerInfluence(const Influence &influence)
    : position(influence.position), has_look(influence.parameter.lengthSquared() > MinLookLengthSquared)
{
    const auto &look = influence.parameter;
    const auto look_length = std::sqrt(look.x * look.x + look.z * look.z);
    look_x = look_length < MinNormalizeLength ? 0.0F : look.x / look_length;
    look_z = look_length < MinNormalizeLength ? 0.0F : look.z / look_length;
    look_y_abs = std::fabs(look.y);
}

std::int32_t EndstoneChunkBuildOrderPolicy::getPlayersPriority(std::span<const PlayerInfluence> players,
                                                               const ChunkPos &cp)
{
    const auto one = _mm_set1_ps(1.0F);
    const auto min_normalize_length = _mm_set1_ps(MinNormalizeLength);
    const auto x = _mm_set1_epi32(cp.x);
    const auto z = _mm_set1_epi32(cp.z);
    auto priority = _mm_set1_epi32(NoPriority);
    const auto last = players.size() - 1;
    for (std::size_t i = 0; i < players.size(); i += 4) {
        const auto &p0 = players[i];
        const auto &p1 = players[std::min(i + 1, last)];
        const auto &p2 = players[std::min(i + 2, last)];
        const auto &p3 = players[std::min(i + 3, last)];
        const auto dx = _mm_sub_epi32(x, _mm_setr_epi32(p0.position.x, p1.position.x, p2.position.x, p3.position.x));
        const auto dz = _mm_sub_epi32(z, _mm_setr_epi32(p0.position.z, p1.position.z, p2.position.z, p3.position.z));
        const auto distance = _mm_sqrt_ps(_mm_cvtepi32_ps(_mm_add_epi32(multiplyLow(dx, dx), multiplyLow(dz, dz))));
        const auto chunk_x = _mm_cvtepi32_ps(dx);
        const auto chunk_z = _mm_cvtepi32_ps(dz);
        const auto chunk_length = _mm_sqrt_ps(_mm_add_ps(_mm_mul_ps(chunk_x, chunk_x), _mm_mul_ps(chunk_z, chunk_z)));
        const auto too_short = _mm_cmplt_ps(chunk_length, min_normalize_length);
        const auto to_chunk_x = _mm_andnot_ps(too_short, _mm_div_ps(chunk_x, chunk_length));
        const auto to_chunk_z = _mm_andnot_ps(too_short, _mm_div_ps(chunk_z, chunk_length));
        const auto look_x = _mm_setr_ps(p0.look_x, p1.look_x, p2.look_x, p3.look_x);
        const auto look_z = _mm_setr_ps(p0.look_z, p1.look_z, p2.look_z, p3.look_z);
        const auto look_y_abs = _mm_setr_ps(p0.look_y_abs, p1.look_y_abs, p2.look_y_abs, p3.look_y_abs);
        const auto facing = _mm_add_ps(_mm_mul_ps(to_chunk_x, look_x), _mm_mul_ps(to_chunk_z, look_z));
        const auto horizontal_factor =
            blend(_mm_cmplt_ps(_mm_setzero_ps(), facing),
                  _mm_add_ps(_mm_mul_ps(_mm_sub_ps(one, facing), _mm_set1_ps(0.75F)), _mm_set1_ps(0.25F)), one);
        const auto factor = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(one, horizontal_factor), look_y_abs), horizontal_factor);
        const auto has_look = _mm_castsi128_ps(_mm_setr_epi32(-std::int32_t{p0.has_look}, -std::int32_t{p1.has_look},
                                                              -std::int32_t{p2.has_look}, -std::int32_t{p3.has_look}));
        const auto score = _mm_cvttps_epi32(blend(has_look, _mm_mul_ps(distance, factor), distance));
        const auto lower = _mm_cmplt_epi32(score, priority);
        priority = _mm_or_si128(_mm_and_si128(lower, score), _mm_andnot_si128(lower, priority));
    }
    alignas(16) std::int32_t lanes[4];
    _mm_store_si128(reinterpret_cast<__m128i *>(lanes), priority);
    return std::min({lanes[0], lanes[1], lanes[2], lanes[3]});
}

EndstoneChunkBuildOrderPolicy::InfluenceGrid::InfluenceGrid(
    const std::unordered_map<std::uint32_t, Influence> &position_map)
{
    auto finite = true;
    for (const auto &[handle, influence] : position_map) {
        if (influence.type != HintType::Player) {
            ticking_areas_.push_back(influence);
            continue;
        }
        players_.emplace_back(influence);
        finite = finite && std::isfinite(influence.parameter.x) && std::isfinite(influence.parameter.y) &&
                 std::isfinite(influence.parameter.z);
    }
    if (players_.size() < MinIndexedPlayers || !finite) {
        return;
    }
    const auto [min_x, max_x] = std::ranges::minmax(players_, {}, [](const auto &p) { return p.position.x; });
    const auto [min_z, max_z] = std::ranges::minmax(players_, {}, [](const auto &p) { return p.position.z; });
    min_x_ = min_x.position.x;
    max_x_ = max_x.position.x;
    min_z_ = min_z.position.z;
    max_z_ = max_z.position.z;
    min_cell_x_ = min_x_ >> CellShift;
    min_cell_z_ = min_z_ >> CellShift;
    const std::int64_t cells_x = (max_x_ >> CellShift) - min_cell_x_ + 1;
    const std::int64_t cells_z = (max_z_ >> CellShift) - min_cell_z_ + 1;
    if (cells_x * cells_z > MaxIndexedCells) {
        return;
    }
    cells_x_ = static_cast<int>(cells_x);
    cells_z_ = static_cast<int>(cells_z);

    std::vector<std::uint32_t> cells;
    cells.reserve(players_.size());
    cell_starts_.assign(cells_x_ * cells_z_ + 1, 0);
    for (const auto &player : players_) {
        const auto cell = static_cast<std::uint32_t>(((player.position.z >> CellShift) - min_cell_z_) * cells_x_ +
                                                     ((player.position.x >> CellShift) - min_cell_x_));
        cells.push_back(cell);
        ++cell_starts_[cell + 1];
    }
    for (std::size_t i = 1; i < cell_starts_.size(); ++i) {
        cell_starts_[i] += cell_starts_[i - 1];
    }
    auto next = cell_starts_;
    auto by_cell = players_;
    for (std::size_t i = 0; i < players_.size(); ++i) {
        by_cell[next[cells[i]]++] = players_[i];
    }
    players_ = std::move(by_cell);
}

std::int32_t EndstoneChunkBuildOrderPolicy::InfluenceGrid::getPriority(const ChunkPos &cp) const
{
    auto priority = NoPriority;
    for (const auto &ticking_area : ticking_areas_) {
        priority = std::min(priority, ticking_area.getPriority(cp));
    }
    if (players_.empty()) {
        return priority;
    }
    if (isIndexed(cp)) {
        return getIndexedPriority(cp, priority);
    }
    return std::min(priority, getPlayersPriority(players_, cp));
}

bool EndstoneChunkBuildOrderPolicy::InfluenceGrid::isIndexed(const ChunkPos &cp) const
{
    if (cell_starts_.empty()) {
        return false;
    }
    const std::int64_t x = cp.x;
    const std::int64_t z = cp.z;
    return std::max(std::abs(x - min_x_), std::abs(x - max_x_)) <= MaxPrunedDistance &&
           std::max(std::abs(z - min_z_), std::abs(z - max_z_)) <= MaxPrunedDistance;
}

std::int32_t EndstoneChunkBuildOrderPolicy::InfluenceGrid::getIndexedPriority(const ChunkPos &cp,
                                                                              std::int32_t priority) const
{
    auto limit = unbeatableDistanceSquared(priority);
    std::size_t visited = 0;
    const auto visit = [&](int cell_x, int cell_z) {
        const auto cell = static_cast<std::size_t>(cell_z) * cells_x_ + cell_x;
        const auto begin = cell_starts_[cell];
        const auto end = cell_starts_[cell + 1];
        if (begin == end) {
            return;
        }
        visited += end - begin;
        const std::int64_t min_x = std::int64_t{min_cell_x_ + cell_x} << CellShift;
        const std::int64_t min_z = std::int64_t{min_cell_z_ + cell_z} << CellShift;
        const auto gap_x = std::max<std::int64_t>({0, min_x - cp.x, cp.x - (min_x + (1 << CellShift) - 1)});
        const auto gap_z = std::max<std::int64_t>({0, min_z - cp.z, cp.z - (min_z + (1 << CellShift) - 1)});
        if (gap_x * gap_x + gap_z * gap_z >= limit) {
            return;
        }
        priority = std::min(priority, getPlayersPriority({players_.data() + begin, end - begin}, cp));
        limit = unbeatableDistanceSquared(priority);
    };

    const auto cell_x = (cp.x >> CellShift) - min_cell_x_;
    const auto cell_z = (cp.z >> CellShift) - min_cell_z_;
    const auto first_ring = std::max({0, -cell_x, cell_x - cells_x_ + 1, -cell_z, cell_z - cells_z_ + 1});
    for (auto ring = first_ring; visited < players_.size(); ++ring) {
        if (ring == 0) {
            visit(cell_x, cell_z);
            continue;
        }
        const auto gap = (std::int64_t{ring - 1} << CellShift) + 1;
        if (gap * gap >= limit) {
            break;
        }
        const auto min_x = std::max(cell_x - ring, 0);
        const auto max_x = std::min(cell_x + ring, cells_x_ - 1);
        for (const auto z : {cell_z - ring, cell_z + ring}) {
            if (z >= 0 && z < cells_z_) {
                for (auto x = min_x; x <= max_x; ++x) {
                    visit(x, z);
                }
            }
        }
        const auto min_z = std::max(cell_z - ring + 1, 0);
        const auto max_z = std::min(cell_z + ring - 1, cells_z_ - 1);
        for (const auto x : {cell_x - ring, cell_x + ring}) {
            if (x >= 0 && x < cells_x_) {
                for (auto z = min_z; z <= max_z; ++z) {
                    visit(x, z);
                }
            }
        }
    }
    return priority;
}

EndstoneChunkBuildOrderPolicy::EndstoneChunkBuildOrderPolicy(::Dimension &dimension)
    : scheduler_(ChunkTaskScheduler::create(dimension, *this))
{
    std::scoped_lock lock(policies_mutex);
    policies.push_back(this);
}

EndstoneChunkBuildOrderPolicy::~EndstoneChunkBuildOrderPolicy()
{
    std::scoped_lock lock(policies_mutex);
    std::erase(policies, this);
}

std::int32_t EndstoneChunkBuildOrderPolicy::getChunkRebuildPriority(const ChunkPos &cp) const
{
    std::scoped_lock lock(influences_lock_);
    auto priority = influences_ ? influences_->getPriority(cp) : NoPriority;
    priority = priority == NoPriority ? 0 : priority;
    return priority;
}

std::uint32_t EndstoneChunkBuildOrderPolicy::registerForUpdates()
{
    std::scoped_lock lock(position_map_mutex_);
    return ++last_handle_;
}

void EndstoneChunkBuildOrderPolicy::unregisterForUpdates(std::uint32_t handle)
{
    std::scoped_lock lock(position_map_mutex_);
    position_map_.erase(handle);
}

void EndstoneChunkBuildOrderPolicy::setPlayerInfluence(std::uint32_t handle, const ChunkPos &player_position,
                                                       const Vec3 &player_movement_direction)
{
    std::scoped_lock lock(position_map_mutex_);
    const auto &direction = player_movement_direction;
    const auto length = std::sqrt(direction.lengthSquared());
    const auto parameter = length < MinNormalizeLength
                             ? Vec3(0.0F, 0.0F, 0.0F)
                             : Vec3(direction.x / length, direction.y / length, direction.z / length);
    position_map_[handle] = {player_position, parameter, HintType::Player};
}

void EndstoneChunkBuildOrderPolicy::setTickingAreaInfluence(std::uint32_t handle, const ChunkPos &ticking_area_position,
                                                            int size_x, int size_z, bool is_circle, bool preload)
{
    std::scoped_lock lock(position_map_mutex_);
    const auto parameter = Vec3(static_cast<float>(size_x), preload ? 1.0F : 0.0F, static_cast<float>(size_z));
    position_map_[handle] = {ticking_area_position, parameter,
                             is_circle ? HintType::TickingAreaCircle : HintType::TickingAreaBox};
}

void EndstoneChunkBuildOrderPolicy::updateInfluences()
{
    std::scoped_lock lock(position_map_mutex_);
    influences_updated_ = true;
}

ChunkTaskScheduler *EndstoneChunkBuildOrderPolicy::getScheduler() const
{
    return scheduler_.get();
}

void EndstoneChunkBuildOrderPolicy::publishInfluences()
{
    std::scoped_lock lock(policies_mutex);
    for (auto *policy : policies) {
        policy->publish();
    }
}

void EndstoneChunkBuildOrderPolicy::publish()
{
    std::scoped_lock lock(position_map_mutex_);
    if (!influences_updated_) {
        return;
    }
    influences_updated_ = false;
    std::unique_ptr<const InfluenceGrid> influences = std::make_unique<InfluenceGrid>(position_map_);
    {
        std::scoped_lock influences_lock(influences_lock_);
        influences_.swap(influences);
    }
}

}  // namespace endstone::core
