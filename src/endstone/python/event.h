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

#include <pybind11/pybind11.h>

#include "endstone/event/event.h"

namespace py = pybind11;

namespace endstone::python {

class PyEvent : public Event, public py::trampoline_self_life_support {
public:
    using Event::Event;

    [[nodiscard]] std::string getEventName() const override
    {
        py::gil_scoped_acquire gil;
        const auto type = py::type::of(self());
        const auto module = type.attr("__module__").cast<std::string>();
        const auto qualname = type.attr("__qualname__").cast<std::string>();
        if (module.starts_with("endstone.")) {
            return qualname;
        }
        return std::format("{}.{}", module, qualname);
    }

private:
    [[nodiscard]] bool isCancellable() const override
    {
        py::gil_scoped_acquire gil;
        return py::isinstance(self(), py::module_::import("endstone.event").attr("Cancellable"));
    }

    [[nodiscard]] bool isCancelled() const override
    {
        py::gil_scoped_acquire gil;
        return py::getattr(self(), "is_cancelled", py::bool_(false)).cast<bool>();
    }

    [[nodiscard]] py::object self() const
    {
        return py::cast(static_cast<const Event *>(this), py::return_value_policy::reference);
    }
};

}  // namespace endstone::python
