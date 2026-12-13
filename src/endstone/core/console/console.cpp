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

#include "endstone/core/console/console.h"

#include <iostream>
#include <string_view>

#ifdef _WIN32
#include <Windows.h>
#else
#include <poll.h>
#include <signal.h>
#include <strings.h>
#include <unistd.h>

#include <array>
#include <cerrno>

#include <sys/eventfd.h>
#endif

namespace endstone::core {
namespace {
bool is_true(const char *v)
{
    if (!v) {
        return false;
    }
    std::string s(v);
    for (auto &c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return (s == "1" || s == "true" || s == "yes" || s == "on");
}
}  // namespace

EndstoneConsole::EndstoneConsole()
{
    const char *value = std::getenv("ENDSTONE_USE_INTERACTIVE_CONSOLE");
    if (is_true(value)) {
        rx_ = replxx::Replxx{};
        // commit on LF too, so LF-terminated piped consoles (e.g. Pterodactyl) submit commands
        rx_->bind_key_internal(replxx::Replxx::KEY::control('J'), "commit_line");
        auto send_interrupt = [] {
#ifdef _WIN32
            GenerateConsoleCtrlEvent(CTRL_C_EVENT, 0);
#else
            kill(getpid(), SIGINT);
#endif
        };
        rx_->bind_key(replxx::Replxx::KEY::control('C'), [send_interrupt](char32_t) {
            send_interrupt();
            return replxx::Replxx::ACTION_RESULT::CONTINUE;
        });
        rx_->bind_key(replxx::Replxx::KEY::control('D'), [this, send_interrupt](char32_t code) {
            if (std::string_view(rx_->get_state().text()).empty()) {
                send_interrupt();
                return replxx::Replxx::ACTION_RESULT::CONTINUE;
            }
            return rx_->invoke(replxx::Replxx::ACTION::SEND_EOF, code);
        });
        rx_->history_load(".console_history");
    }
#ifndef _WIN32
    wake_fd_ = ::eventfd(0, EFD_CLOEXEC);
#endif
}
EndstoneConsole::~EndstoneConsole()
{
    if (rx_.has_value()) {
        rx_->history_save(".console_history");
    }
#ifdef _WIN32
    if (auto *thread = reader_.load()) {
        CloseHandle(thread);
    }
#else
    if (wake_fd_ >= 0) {
        ::close(wake_fd_);
    }
#endif
}

std::optional<std::string> EndstoneConsole::readLine(const std::string &prompt)
{
#ifdef _WIN32
    if (!reader_.load()) {
        HANDLE thread = nullptr;
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &thread, 0, FALSE,
                        DUPLICATE_SAME_ACCESS);
        reader_ = thread;
    }
    const bool interactive = rx_.has_value();
#else
    const char *term = std::getenv("TERM");
    const bool interactive =
        rx_.has_value() && ::isatty(STDIN_FILENO) &&
        !(term && (!::strcasecmp(term, "dumb") || !::strcasecmp(term, "cons25") || !::strcasecmp(term, "emacs")));
#endif
    if (interrupted_) {
        return std::nullopt;
    }
    std::string line;
    if (interactive) {
        const char *cstr = rx_->input(prompt);
        if (!cstr || interrupted_) {
            return std::nullopt;
        }
        line = cstr;
    }
    else {
#ifdef _WIN32
        std::getline(std::cin, line);
        if (!std::cin.good() || interrupted_) {
            return std::nullopt;
        }
#else
        auto pos = buffer_.find('\n');
        while (pos == std::string::npos) {
            std::array<pollfd, 2> fds{{{STDIN_FILENO, POLLIN, 0}, {wake_fd_, POLLIN, 0}}};
            if (::poll(fds.data(), fds.size(), -1) < 0) {
                if (errno == EINTR) {
                    continue;
                }
                return std::nullopt;
            }
            if (fds[1].revents != 0) {
                return std::nullopt;
            }
            std::array<char, 4096> buf;
            const auto n = ::read(STDIN_FILENO, buf.data(), buf.size());
            if (n < 0 && errno == EINTR) {
                continue;
            }
            if (n <= 0) {
                return std::nullopt;
            }
            buffer_.append(buf.data(), static_cast<std::size_t>(n));
            pos = buffer_.find('\n');
        }
        line = buffer_.substr(0, pos);
        buffer_.erase(0, pos + 1);
#endif
        if (line.ends_with('\r')) {
            line.pop_back();
        }
    }
    if (rx_.has_value() && !line.empty()) {
        rx_->history_add(line);
    }
    return line;
}

void EndstoneConsole::interrupt()
{
    interrupted_ = true;
    if (rx_.has_value()) {
        rx_->emulate_key_press(replxx::Replxx::KEY::ENTER);
    }
#ifdef _WIN32
    if (auto *thread = reader_.load()) {
        for (int i = 0; i < 100 && WaitForSingleObject(thread, 10) == WAIT_TIMEOUT; ++i) {
            CancelSynchronousIo(thread);
        }
    }
#else
    ::eventfd_write(wake_fd_, 1);
#endif
}

void EndstoneConsole::printAbove(std::string_view message)
{
    const bool has_nl = !message.empty() && message.back() == '\n';
    if (rx_.has_value()) {
        if (has_nl) {
            rx_->print("%.*s", message.size(), message.data());
        }
        else {
            rx_->print("%.*s\n", message.size(), message.data());
        }
    }
    else {
        if (has_nl) {
            std::cout.write(message.data(), static_cast<std::streamsize>(message.size()));
        }
        else {
            std::cout.write(message.data(), static_cast<std::streamsize>(message.size()));
            std::cout.put('\n');
        }
        std::cout.flush();
    }
}

EndstoneConsole &EndstoneConsole::getInstance()
{
    static EndstoneConsole console;
    return console;
}
}  // namespace endstone::core
