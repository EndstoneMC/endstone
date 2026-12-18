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

#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include <pybind11/operators.h>
#include <pybind11/stl_bind.h>

namespace endstone::python {

template <typename Vector>
class ListIterator {
public:
    explicit ListIterator(Vector &vector) : vector_(vector) {}

    typename Vector::reference operator*() const { return vector_[index_]; }

    ListIterator &operator++()
    {
        ++index_;
        return *this;
    }

    bool operator==(std::default_sentinel_t) const { return index_ >= vector_.size(); }

private:
    Vector &vector_;
    std::size_t index_ = 0;
};

template <typename Vector, typename holder_type = pybind11::default_holder_type<Vector>, typename... Args>
pybind11::class_<Vector, holder_type> bind_vector(pybind11::handle scope, std::string const &name, Args &&...args)
{
    auto cl = pybind11::bind_vector<Vector, holder_type>(scope, name, std::forward<Args>(args)...);
    cl.attr("__iter__") = pybind11::cpp_function(
        [](Vector &vector) {
            return pybind11::make_iterator<pybind11::return_value_policy::reference_internal, ListIterator<Vector>,
                                           std::default_sentinel_t, typename Vector::reference>(
                ListIterator<Vector>(vector), std::default_sentinel);
        },
        pybind11::name("__iter__"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    return cl;
}

template <typename Map>
class MapIterator {
public:
    explicit MapIterator(Map &map) : map_(map), size_(map.size())
    {
        if (!map.empty()) {
            key_ = map.begin()->first;
        }
    }

    typename Map::value_type &operator*() const { return *current(); }

    MapIterator &operator++()
    {
        const auto next = std::next(current());
        if (next == map_.end()) {
            key_.reset();
        }
        else {
            key_ = next->first;
        }
        return *this;
    }

    bool operator==(std::default_sentinel_t) const { return !key_.has_value(); }

private:
    typename Map::iterator current() const
    {
        if (map_.size() != size_) {
            throw std::runtime_error("dictionary changed size during iteration");
        }
        const auto it = map_.find(*key_);
        if (it == map_.end()) {
            throw std::runtime_error("dictionary keys changed during iteration");
        }
        return it;
    }

    Map &map_;
    std::size_t size_;
    std::optional<typename Map::key_type> key_;
};

template <typename Map>
struct KeysView : pybind11::detail::KeysViewImpl<Map> {
    using pybind11::detail::KeysViewImpl<Map>::KeysViewImpl;
    pybind11::iterator iter() override
    {
        return pybind11::make_key_iterator(MapIterator<Map>(this->map), std::default_sentinel);
    }
};

template <typename Map>
struct ValuesView : pybind11::detail::ValuesViewImpl<Map> {
    using pybind11::detail::ValuesViewImpl<Map>::ValuesViewImpl;
    pybind11::iterator iter() override
    {
        return pybind11::make_value_iterator(MapIterator<Map>(this->map), std::default_sentinel);
    }
};

template <typename Map>
struct ItemsView : pybind11::detail::ItemsViewImpl<Map> {
    using pybind11::detail::ItemsViewImpl<Map>::ItemsViewImpl;
    pybind11::iterator iter() override
    {
        return pybind11::make_iterator(MapIterator<Map>(this->map), std::default_sentinel);
    }
};

template <typename Map, typename holder_type = pybind11::default_holder_type<Map>, typename... Args>
pybind11::class_<Map, holder_type> bind_map(pybind11::handle scope, std::string const &name, Args &&...args)
{
    auto cl = pybind11::bind_map<Map, holder_type>(scope, name, std::forward<Args>(args)...);
    cl.def(pybind11::init([](const pybind11::dict &other) {
               Map map;
               for (const auto &[key, value] : other) {
                   map[pybind11::cast<typename Map::key_type>(key)] = pybind11::cast<typename Map::mapped_type>(value);
               }
               return map;
           }),
           pybind11::arg("other"));
    cl.def(pybind11::self == pybind11::self);
    cl.def(pybind11::self != pybind11::self);
    cl.attr("__iter__") = pybind11::cpp_function(
        [](Map &map) { return pybind11::make_key_iterator(MapIterator<Map>(map), std::default_sentinel); },
        pybind11::name("__iter__"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    cl.attr("keys") = pybind11::cpp_function(
        [](Map &map) { return std::unique_ptr<pybind11::detail::keys_view>(new KeysView<Map>(map)); },
        pybind11::name("keys"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    cl.attr("values") = pybind11::cpp_function(
        [](Map &map) { return std::unique_ptr<pybind11::detail::values_view>(new ValuesView<Map>(map)); },
        pybind11::name("values"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    cl.attr("items") = pybind11::cpp_function(
        [](Map &map) { return std::unique_ptr<pybind11::detail::items_view>(new ItemsView<Map>(map)); },
        pybind11::name("items"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    pybind11::implicitly_convertible<pybind11::dict, Map>();
    return cl;
}

}  // namespace endstone::python
