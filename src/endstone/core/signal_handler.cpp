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

#include "endstone/core/signal_handler.h"

#include <csignal>

#include "endstone/core/server.h"

#ifdef _WIN32
#include <Windows.h>

#include <chrono>
#include <thread>
#endif

namespace endstone::core {
namespace {
#ifdef _WIN32
BOOL WINAPI console_ctrl_handler(DWORD event)
{
    switch (event) {
    case CTRL_C_EVENT: {
        EndstoneServer::halt();
        return TRUE;
    }
    case CTRL_CLOSE_EVENT: {
        EndstoneServer::halt();
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        return TRUE;
    }
    default:
        return FALSE;
    }
}
#endif

#ifdef __linux__
void console_signal_handler(int)
{
    EndstoneServer::halt();
}
#endif
}  // namespace

SignalHandler::SignalHandler()
{
#ifdef _WIN32
    SetConsoleCtrlHandler(console_ctrl_handler, TRUE);
#endif
#ifdef __linux__
    struct sigaction action{};
    sigfillset(&action.sa_mask);
    action.sa_handler = console_signal_handler;
    sigaction(SIGINT, &action, nullptr);
    sigaction(SIGTERM, &action, nullptr);
    struct sigaction previous_sighup{};
    sigaction(SIGHUP, nullptr, &previous_sighup);
    if (previous_sighup.sa_handler != SIG_IGN) {
        sigaction(SIGHUP, &action, nullptr);
    }
#endif
}

}  // namespace endstone::core
