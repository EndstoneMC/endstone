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

#include "endstone/core/crash_handler.h"

#include <algorithm>
#include <cctype>
#include <ranges>
#include <unordered_set>

#ifdef _WIN32
#include <Windows.h>
#endif

#ifdef __linux__
#include <csignal>
#endif

#include <sentry.h>

#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <string>

#include <cpptrace/cpptrace.hpp>
#include <cpptrace/formatting.hpp>
#include <date/date.h>
#include <spdlog/spdlog.h>

#include "bedrock/shared_constants.h"
#include "endstone/core/os.h"
#include "endstone/detail.h"
#include "endstone/runtime/runtime.h"

namespace fs = std::filesystem;

namespace endstone::core {

namespace {

const cpptrace::formatter &get_formatter()
{
    static auto formatter = cpptrace::formatter{}  //
                                .transform([](cpptrace::stacktrace_frame frame) {
                                    if (frame.filename.empty()) {
                                        frame.filename = frame.get_object_info().object_path;
                                    }
                                    return frame;
                                })
                                .filter([](const cpptrace::stacktrace_frame &frame) {
                                    auto filename = cpptrace::basename(frame.filename);
                                    if (filename.starts_with("sentry_") || filename.starts_with("crashpad_")) {
                                        return false;
                                    }
                                    std::ranges::transform(filename, filename.begin(), ::tolower);
                                    if (filename.starts_with("libc.so") || filename.starts_with("libc++.so")) {
                                        return false;
                                    }
                                    static const std::unordered_set<std::string_view> ignored_modules = {
                                        "crash_handler.cpp", "ntdll.dll",        "kernel32.dll", "kernelbase.dll",
                                        "ucrtbase.dll",      "pthread_create.c", "clone3.s"};
                                    if (ignored_modules.contains(filename)) {
                                        return false;
                                    }
                                    return true;
                                })
                                .filtered_frame_placeholders(false)
                                .addresses(cpptrace::formatter::address_mode::object)
                                .paths(cpptrace::formatter::path_mode::basename)
                                .snippets(true);
    return formatter;
}

#ifdef _WIN32
struct exception_slot {
    DWORD code;
    const char *name;
    const char *description;
};

const exception_slot EXCEPTION_DEFINITIONS[] = {
    {EXCEPTION_ACCESS_VIOLATION, "EXCEPTION_ACCESS_VIOLATION", "AccessViolation"},
    {EXCEPTION_ARRAY_BOUNDS_EXCEEDED, "EXCEPTION_ARRAY_BOUNDS_EXCEEDED", "ArrayBoundsExceeded"},
    {EXCEPTION_BREAKPOINT, "EXCEPTION_BREAKPOINT", "BreakPoint"},
    {EXCEPTION_DATATYPE_MISALIGNMENT, "EXCEPTION_DATATYPE_MISALIGNMENT", "DatatypeMisalignment"},
    {EXCEPTION_FLT_DENORMAL_OPERAND, "EXCEPTION_FLT_DENORMAL_OPERAND", "FloatDenormalOperand"},
    {EXCEPTION_FLT_DIVIDE_BY_ZERO, "EXCEPTION_FLT_DIVIDE_BY_ZERO", "FloatDivideByZero"},
    {EXCEPTION_FLT_INEXACT_RESULT, "EXCEPTION_FLT_INEXACT_RESULT", "FloatInexactResult"},
    {EXCEPTION_FLT_INVALID_OPERATION, "EXCEPTION_FLT_INVALID_OPERATION", "FloatInvalidOperation"},
    {EXCEPTION_FLT_OVERFLOW, "EXCEPTION_FLT_OVERFLOW", "FloatOverflow"},
    {EXCEPTION_FLT_STACK_CHECK, "EXCEPTION_FLT_STACK_CHECK", "FloatStackCheck"},
    {EXCEPTION_FLT_UNDERFLOW, "EXCEPTION_FLT_UNDERFLOW", "FloatUnderflow"},
    {EXCEPTION_ILLEGAL_INSTRUCTION, "EXCEPTION_ILLEGAL_INSTRUCTION", "IllegalInstruction"},
    {EXCEPTION_IN_PAGE_ERROR, "EXCEPTION_IN_PAGE_ERROR", "InPageError"},
    {EXCEPTION_INT_DIVIDE_BY_ZERO, "EXCEPTION_INT_DIVIDE_BY_ZERO", "IntegerDivideByZero"},
    {EXCEPTION_INT_OVERFLOW, "EXCEPTION_INT_OVERFLOW", "IntegerOverflow"},
    {EXCEPTION_INVALID_DISPOSITION, "EXCEPTION_INVALID_DISPOSITION", "InvalidDisposition"},
    {EXCEPTION_NONCONTINUABLE_EXCEPTION, "EXCEPTION_NONCONTINUABLE_EXCEPTION", "NonContinuableException"},
    {EXCEPTION_PRIV_INSTRUCTION, "EXCEPTION_PRIV_INSTRUCTION", "PrivilgedInstruction"},
    {EXCEPTION_SINGLE_STEP, "EXCEPTION_SINGLE_STEP", "SingleStep"},
    {EXCEPTION_STACK_OVERFLOW, "EXCEPTION_STACK_OVERFLOW", "StackOverflow"}};
#endif

#ifdef __linux__
struct signal_slot {
    int signal;
    const char *name;
    const char *description;
};

const signal_slot SIGNAL_DEFINITIONS[] = {{SIGILL, "SIGILL", "IllegalInstruction"},
                                          {SIGTRAP, "SIGTRAP", "Trap"},
                                          {SIGABRT, "SIGABRT", "Abort"},
                                          {SIGBUS, "SIGBUS", "BusError"},
                                          {SIGFPE, "SIGFPE", "FloatingPointException"},
                                          {SIGSEGV, "SIGSEGV", "Segfault"}};
#endif

void print_crash_message(std::ostream &stream, const sentry_ucontext_t *ctx, const std::string &platform)
{
    stream << "=== ENDSTONE CRASHED! ===" << '\n'
           << std::left << std::setw(18) << "Platform:" << platform << '\n'
           << std::left << std::setw(18) << "Endstone version:" << ENDSTONE_VERSION << '\n'
           << std::left << std::setw(18) << "Api version:" << ENDSTONE_API_VERSION << '\n';
#ifdef _WIN32
    const auto *record = ctx->exception_ptrs.ExceptionRecord;
    stream << std::left << std::setw(18) << "Exception code:" << "0x" << std::hex << record->ExceptionCode;
    for (const auto &[code, name, description] : EXCEPTION_DEFINITIONS) {
        if (code == record->ExceptionCode) {
            stream << " (" << name << ") - " << description;
        }
    }
#else
    const auto signum = ctx->signum;
    stream << std::left << std::setw(18) << "Signal:" << "0x" << std::hex << signum;
    for (const auto &[signal, name, description] : SIGNAL_DEFINITIONS) {
        if (signal == signum) {
            stream << " (" << name << ") - " << description;
        }
    }
#endif
    stream << "\n";
}

std::string get_filename_formatted_date_time()
{
    const auto now = std::chrono::system_clock::now();
    const auto tp = date::floor<std::chrono::seconds>(now);
    std::ostringstream oss;
    oss << date::format("%Y-%m-%d-%H.%M.%S", tp);
    return oss.str();
}

sentry_value_t on_crash(const sentry_ucontext_t *ctx, const sentry_value_t event, void *closure)
{
    const auto &platform = *static_cast<const std::string *>(closure);
    const auto stacktrace = cpptrace::generate_trace();
    print_crash_message(std::cerr, ctx, platform);
    print_stacktrace(std::cerr, stacktrace);

    try {
        fs::path path = "./crash_reports/";
        fs::create_directories(path);
        path = path / std::format("crash-{}-server.txt", get_filename_formatted_date_time());
        std::ofstream out(path, std::ios::out | std::ios::trunc);
        print_crash_message(out, ctx, platform);
        print_stacktrace(out, stacktrace);
        std::cout << std::format("\033[31mThis crash report has been saved to: {}\033[0m\n", absolute(path).string());
    }
    catch (...) {
        std::cout << "\033[31mWe were unable to save this crash report to disk.\033[0m\n";
    }
    return event;
}
}  // namespace

CrashHandler::CrashHandler()
{
    platform_ = std::format("{} {} ({})", os::name(), os::version(), os::arch());

    constexpr auto dsn =
        "https://69c28eeaef4651abcf0bbeace6a1175c@o4508553519431680.ingest.de.sentry.io/4508569040519248";
    constexpr std::string_view release = "endstone@" ENDSTONE_VERSION;
    constexpr bool is_dev = release.find("dev") != std::string_view::npos;

    sentry_options_t *options = sentry_options_new();
    sentry_options_set_dsn(options, dsn);

    // use the handler bundled next to the runtime library so its RPATH finds the vendored libc++
#ifdef _WIN32
    constexpr auto handler_name = "crashpad_handler.exe";
#else
    constexpr auto handler_name = "crashpad_handler";
#endif
    const auto handler_path = fs::path{runtime::get_module_pathname()}.parent_path() / handler_name;
    sentry_options_set_handler_path(options, handler_path.string().c_str());

    sentry_options_set_database_path(options, ".sentry-native");
    sentry_options_set_release(options, std::string(release).c_str());
    sentry_options_set_on_crash(options, on_crash, &platform_);
    sentry_options_set_environment(options, is_dev ? "development" : "production");
    sentry_options_set_enable_logs(options, 0);
    sentry_options_set_enable_metrics(options, 0);
    sentry_init(options);

    sentry_set_tag("api_version", ENDSTONE_API_VERSION);
    sentry_set_tag("minecraft_version",
                   std::format("{}.{}", SharedConstants::MinorVersion, SharedConstants::PatchVersion).c_str());
    const auto host = sentry_value_new_object();
    sentry_value_set_by_key(host, "arch", sentry_value_new_string(os::arch().c_str()));
    sentry_value_set_by_key(host, "processor_count", sentry_value_new_int32(os::active_processor_count()));
    sentry_set_context("host", host);
}

CrashHandler::~CrashHandler()
{
    sentry_close();
}

void print_stacktrace(std::ostream &stream, const cpptrace::stacktrace &stacktrace)
{
    get_formatter().print(stream, stacktrace);
}

}  // namespace endstone::core
