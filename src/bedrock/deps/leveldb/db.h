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
#include <string>

#include "bedrock/bedrock.h"

namespace leveldb {

class Cache;
class Comparator;
class Env;
class FilterPolicy;
class Logger;

enum CompressionType : int {
    kNoCompression = 0x0,
    kSnappyCompression = 0x1,
    kZstdCompression = 0x2,
    kZlibRawCompression = 0x4,
};

struct Options {
    const Comparator *comparator;
    bool create_if_missing;
    bool error_if_exists;
    bool paranoid_checks;
    Env *env;
    Logger *info_log;
    std::size_t write_buffer_size;
    int max_open_files;
    Cache *block_cache;
    std::size_t block_size;
    int block_restart_interval;
    std::size_t max_file_size;
    CompressionType compression;
    int zstd_compression_level;
    int zlib_compression_level;
    bool reuse_logs;
    const FilterPolicy *filter_policy;
    bool disable_seek_autocompaction;
};
BEDROCK_STATIC_ASSERT_SIZE(Options, 112, 112);

class Status {
public:
    ~Status() { delete[] state_; }

private:
    const char *state_;
};

class DB {
public:
#ifdef __linux__
    ENDSTONE_HOOK static Status Open(const Options &options, const std::string &name, DB **dbptr);
#endif
};

}  // namespace leveldb
