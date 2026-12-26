// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include <atomic>
#include <chrono>
#include <replxx.hxx>
#include <string>

namespace endstone::core {
class EndstoneConsole {
public:
    EndstoneConsole();
    ~EndstoneConsole();
    [[nodiscard]] std::optional<std::string> readLine(const std::string &prompt);
    void printAbove(std::string_view message);
    void interrupt();
    [[nodiscard]] bool isInterrupted() const { return interrupted_; }

    static EndstoneConsole &getInstance();

private:
    std::optional<replxx::Replxx> rx_;
    std::atomic<bool> interrupted_ = false;
#ifdef _WIN32
    std::atomic<void *> reader_ = nullptr;
#else
    int wake_fd_ = -1;
    std::string buffer_;
#endif
};
}  // namespace endstone::core
