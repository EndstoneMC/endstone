#include "bedrock/world/level/block/liquid_block.h"

#include <memory>
#include <optional>
#include <string>

#include "bedrock/world/level/block/block.h"
#include "bedrock/world/level/block/block_descriptor.h"
#include "bedrock/world/level/block/states/vanilla_block_states.h"
#include "bedrock/world/level/block/vanilla_block_type_ids.h"
#include "bedrock/world/level/block_source.h"
#include "bedrock/world/level/dimension/dimension.h"
#include "bedrock/world/level/material/material.h"
#include "endstone/core/block/block.h"
#include "endstone/core/block/block_data.h"
#include "endstone/core/block/block_state.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/server.h"
#include "endstone/event/block/block_form_event.h"
#include "endstone/event/block/block_from_to_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;

void LiquidBlockBase::_solidify(BlockSource &region, BlockPos const &pos, BlockPos const &changed_neighbor) const
{
    if (&region.getBlock(pos).getBlockType() != this) {
        return;
    }

    const bool lava = changed_neighbor.y >= pos.y && getMaterial().isType(MaterialType::Lava);
    const HashedString *formed;
    if (lava && region.getLiquidBlock(changed_neighbor).getMaterial().isType(MaterialType::Water)) {
        formed = region.getBlock(pos).getState<int>(VanillaStateIds::LiquidDepth) != 0
                   ? &VanillaBlockTypeIds::Cobblestone
                   : &VanillaBlockTypeIds::Obsidian;
    }
    else if (lava && region.getBlock(changed_neighbor).getBlockType().getName() == VanillaBlockTypeIds::BlueIce &&
             region.getBlock({pos.x, pos.y - 1, pos.z}).getBlockType().getName() == VanillaBlockTypeIds::SoulSoil) {
        formed = &VanillaBlockTypeIds::Basalt;
    }
    else if (changed_neighbor.y == pos.y && getMaterial().isType(MaterialType::Water) &&
             region.getBlock(changed_neighbor).getBlockType().getName() == VanillaBlockTypeIds::BlueIce) {
        formed = &VanillaBlockTypeIds::BrittleIce;
    }
    else {
        return;
    }

    const auto *placed = ScriptModuleMinecraft::ScriptBlockUtils::createBlockDescriptor(
                             std::string(formed->getStringView()), std::nullopt)
                             .tryGetBlockNoLogging();
    if (placed == nullptr) {
        return;
    }

    // Endstone begins
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (server.getEndstonePluginManager().isEventRegistered<endstone::BlockFormEvent>() &&
        !region.isInstaticking(pos)) {
        auto event = EndstoneEventFactory::call<endstone::BlockFormEvent>(
            endstone::core::EndstoneBlock::at(region, pos),
            std::make_shared<endstone::core::EndstoneBlockState>(region.getDimension().getEndstoneDimension(), pos,
                                                                 *placed));
        if (event->isCancelled()) {
            return;
        }
        const auto data = event->getNewState()->getData();
        placed = &static_cast<const endstone::core::EndstoneBlockData &>(*data).getHandle();
    }
    // Endstone ends

    region.setBlock(pos, *placed, UPDATE_ALL, nullptr, {});
    if (getMaterial().isType(MaterialType::Lava) && !region.isInstaticking(pos)) {
        emitFizzParticle(region, pos);
    }
}

void LiquidBlock::_trySpreadTo(BlockSource &region, BlockPos const &pos, int neighbor, BlockPos const &flow_from_pos,
                               FacingID flow_from_direction) const
{
    if (!region.isInstaticking(pos)) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        if (server.getEndstonePluginManager().isEventRegistered<endstone::BlockFromToEvent>() &&
            _canSpreadTo(region, pos, flow_from_pos, flow_from_direction)) {
            auto event = EndstoneEventFactory::call<endstone::BlockFromToEvent>(
                endstone::core::EndstoneBlock::at(region, flow_from_pos),
                endstone::core::EndstoneBlock::at(region, pos));
            if (event->isCancelled()) {
                return;
            }
        }
    }
    ENDSTONE_HOOK_CALL_ORIGINAL(&LiquidBlock::_trySpreadTo, this, region, pos, neighbor, flow_from_pos,
                                flow_from_direction);
}
