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

#include <format>
#include <string>
#include <string_view>
#include <utility>

#include <pybind11/chrono.h>
#include <pybind11/functional.h>
#include <pybind11/native_enum.h>
#include <pybind11/operators.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/stl/filesystem.h>
#include <pybind11/stl_bind.h>

#include "endstone/endstone.hpp"
#include "poly.h"
#include "type_caster.h"

template <typename... Ts>
struct type_list {};

namespace endstone::python {
template <typename Class>
Class def_registry_type(Class cls)
{
    using T = typename Class::type;
    auto name = cls.attr("__name__").template cast<std::string>();
    cls.def("__str__", [](const T &self) { return std::string(self.getId()); })
        .def("__repr__", [name = std::move(name)](const T &self) { return std::format("{}({})", name, self.getId()); })
        .def("__hash__", [](const T &self) { return pybind11::hash(pybind11::str(std::string(self.getId()))); })
        .def(pybind11::self == pybind11::self)  // NOLINT(misc-redundant-expression)
        .def(pybind11::self != pybind11::self)  // NOLINT(misc-redundant-expression)
        .def(pybind11::self == std::string_view())
        .def(pybind11::self != std::string_view())
        .def(
            "__eq__",
            [](const T &self, const Identifier<void> &id) { return std::string(self.getId()) == std::string(id); },
            pybind11::is_operator())
        .def(
            "__ne__",
            [](const T &self, const Identifier<void> &id) { return std::string(self.getId()) != std::string(id); },
            pybind11::is_operator());
    return cls;
}
}  // namespace endstone::python
