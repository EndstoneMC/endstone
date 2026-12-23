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

#include "bedrock/server/dedicated_server.h"

#include <cstdlib>

#include <entt/locator/locator.hpp>
#include <pybind11/pybind11.h>

#include "endstone/core/console/console.h"
#include "endstone/runtime/hook.h"

namespace py = pybind11;

ServerExitCode DedicatedServer::start(const std::string &session_id, const Bedrock::ActivationArguments &args)
{
#ifdef _WIN32
    wchar_t *executable = nullptr;
    _wdupenv_s(&executable, nullptr, L"ENDSTONE_PYTHON_EXECUTABLE");
#else
    const char *path = std::getenv("ENDSTONE_PYTHON_EXECUTABLE");
    const wchar_t *executable = path != nullptr ? Py_DecodeLocale(path, nullptr) : nullptr;
#endif
    if (executable != nullptr) {
        PYBIND11_WARNING_PUSH
        PYBIND11_WARNING_DISABLE_CLANG("-Wdeprecated-declarations")
        Py_SetProgramName(executable);
        PYBIND11_WARNING_POP
    }
    Py_InitializeEx(0);
    py::module_::import("sys").attr("path").attr("insert")(0, "");
    py::module_::import("threading");  // https://github.com/pybind/pybind11/issues/2197
    py::module_::import("numpy");      // https://github.com/numpy/numpy/issues/24833

    // Release the GIL
    py::gil_scoped_release release{};

    // Start the dedicated server (call origin)
    entt::locator<DedicatedServer *>::emplace(this);
    auto result = ENDSTONE_HOOK_CALL_ORIGINAL(&DedicatedServer::start, this, session_id, args);
    endstone::core::EndstoneConsole::getInstance().interrupt();

    // Clean up
    entt::locator<endstone::core::EndstoneServer>::reset();
    entt::locator<DedicatedServer>::reset();
    return result;
}

bool DedicatedServer::stop()
{
    if (wants_to_quit_) {
        return false;
    }
    auto result = ENDSTONE_HOOK_CALL_ORIGINAL(&DedicatedServer::stop, this);
    endstone::core::EndstoneConsole::getInstance().interrupt();
    return result;
}
