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

#include "bedrock/deps/leveldb/db.h"
#include "endstone/runtime/hook.h"

leveldb::Status leveldb::DB::Open(const Options &options, const std::string &name, DB **dbptr)
{
    // #blameMojang - LevelDB queues a table for compaction after about a hundred reads that miss in it. Chunk loads
    // spend that in minutes, so a server rewrites hundreds of megabytes for every megabyte it saves.
    // Fix: use LevelDB's own switch and compact by size alone.
    auto tuned = options;
    tuned.disable_seek_autocompaction = true;
    return ENDSTONE_HOOK_CALL_ORIGINAL(&DB::Open, tuned, name, dbptr);
}
