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
#include <vector>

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

template <typename Set>
class SetIterator {
public:
    using value_type = typename Set::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type *;
    using reference = const value_type &;
    using iterator_category = std::forward_iterator_tag;

    SetIterator(const Set &set, std::shared_ptr<const std::vector<value_type>> items, std::size_t index)
        : set_(&set), items_(std::move(items)), size_(set.size()), index_(index)
    {
    }

    reference operator*() const
    {
        check();
        return (*items_)[index_];
    }

    SetIterator &operator++()
    {
        check();
        ++index_;
        return *this;
    }

    bool operator==(const SetIterator &other) const { return index_ == other.index_; }

private:
    void check() const
    {
        if (set_->size() != size_) {
            throw std::runtime_error("Set changed size during iteration");
        }
    }

    const Set *set_;
    std::shared_ptr<const std::vector<value_type>> items_;
    std::size_t size_;
    std::size_t index_;
};

template <typename Set, typename holder_type = pybind11::default_holder_type<Set>, typename... Args>
pybind11::class_<Set, holder_type> bind_set(pybind11::handle scope, std::string const &name, Args &&...args)
{
    namespace py = pybind11;
    using T = typename Set::value_type;
    const auto snapshot = [](const py::handle &value) {
        return py::set(py::reinterpret_borrow<py::object>(value));
    };
    const auto try_load = [](const py::handle &value) -> std::optional<T> {
        if (value.is_none()) {
            return std::nullopt;
        }
        py::detail::make_caster<T> caster;
        if (!caster.load(value, true)) {
            return std::nullopt;
        }
        return py::detail::cast_op<T>(std::move(caster));
    };
    const auto load = [name, try_load](const py::handle &value) {
        auto item = try_load(value);
        if (!item.has_value()) {
            throw py::type_error(py::cast<std::string>(py::str("{} cannot hold an object of type {}")
                                                           .format(name, py::type::handle_of(value).attr("__name__"))));
        }
        return std::move(*item);
    };
    auto cls = py::class_<Set, holder_type>(scope, name.c_str(), std::forward<Args>(args)...);
    cls.def("__len__", [](const Set &self) { return self.size(); })
        .def(
            "__iter__",
            [](const Set &self) {
                auto items = std::make_shared<const std::vector<T>>(self.begin(), self.end());
                const auto size = items->size();
                return py::make_iterator(SetIterator<Set>(self, items, 0), SetIterator<Set>(self, items, size));
            },
            py::keep_alive<0, 1>())
        .def("__contains__",
             [try_load](const Set &self, const py::object &value) {
                 const auto item = try_load(value);
                 return item.has_value() && self.contains(*item);
             })
        .def(
            "add", [](Set &self, const T &value) { self.insert(value); }, py::arg("value"))
        .def(
            "discard",
            [try_load](Set &self, const py::object &value) {
                if (const auto item = try_load(value)) {
                    self.erase(*item);
                }
            },
            py::arg("value"))
        .def(
            "remove",
            [try_load](Set &self, const py::object &value) {
                const auto item = try_load(value);
                if (!item.has_value() || self.erase(*item) == 0) {
                    throw py::key_error(py::repr(value));
                }
            },
            py::arg("value"))
        .def("clear", [](Set &self) { self.clear(); })
        .def("copy", [snapshot](const py::object &self) { return snapshot(self); })
        .def("union", [snapshot](const py::object &self,
                                 const py::args &others) { return snapshot(self).attr("union")(*others); })
        .def("intersection",
             [snapshot](const py::object &self, const py::args &others) {
                 return snapshot(self).attr("intersection")(*others);
             })
        .def("difference", [snapshot](const py::object &self,
                                      const py::args &others) { return snapshot(self).attr("difference")(*others); })
        .def(
            "symmetric_difference",
            [snapshot](const py::object &self, const py::object &other) {
                return snapshot(self).attr("symmetric_difference")(other);
            },
            py::arg("other"))
        .def(
            "issubset",
            [snapshot](const py::object &self, const py::object &other) {
                return snapshot(self).attr("issubset")(other);
            },
            py::arg("other"))
        .def(
            "issuperset",
            [snapshot](const py::object &self, const py::object &other) {
                return snapshot(self).attr("issuperset")(other);
            },
            py::arg("other"))
        .def("update",
             [snapshot, load](Set &self, const py::args &others) {
                 for (const auto &other : others) {
                     for (const auto &value : snapshot(other)) {
                         self.insert(load(value));
                     }
                 }
             })
        .def("difference_update",
             [snapshot, try_load](Set &self, const py::args &others) {
                 for (const auto &other : others) {
                     for (const auto &value : snapshot(other)) {
                         if (const auto item = try_load(value)) {
                             self.erase(*item);
                         }
                     }
                 }
             })
        .def("intersection_update",
             [snapshot](const py::object &self, const py::args &others) {
                 const py::set keep = snapshot(self).attr("intersection")(*others);
                 auto &set = py::cast<Set &>(self);
                 for (const auto &value : snapshot(self)) {
                     if (!keep.contains(value)) {
                         set.erase(py::cast<T>(value));
                     }
                 }
             })
        .def(
            "symmetric_difference_update",
            [snapshot, load](Set &self, const py::object &other) {
                for (const auto &value : snapshot(other)) {
                    const auto item = load(value);
                    if (self.erase(item) == 0) {
                        self.insert(item);
                    }
                }
            },
            py::arg("other"));
    const auto mutable_set = py::module_::import("collections.abc").attr("MutableSet");
    for (const auto *mixin :
         {"__eq__", "__lt__", "__le__", "__gt__", "__ge__", "__and__", "__rand__", "__or__", "__ror__", "__sub__",
          "__rsub__", "__xor__", "__rxor__", "__iand__", "__ior__", "__isub__", "__ixor__", "isdisjoint", "pop"}) {
        cls.attr(mixin) = mutable_set.attr(mixin);
    }
    const auto builtins = py::module_::import("builtins");
    cls.attr("__hash__") = py::none();
    cls.attr("_from_iterable") = builtins.attr("staticmethod")(builtins.attr("set"));
    mutable_set.attr("register")(cls);
    return cls;
}

}  // namespace endstone::python
