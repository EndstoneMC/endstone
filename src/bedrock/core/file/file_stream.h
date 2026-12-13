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
#include <istream>
#include <streambuf>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/core/file/file.h"
#include "bedrock/core/file/file_open_mode.h"

namespace Core {
class FileStdStreamBuf : public std::streambuf {
public:
    FileStdStreamBuf(const std::size_t buffer_size);
    ~FileStdStreamBuf() override;
    int_type underflow() override;
    int_type overflow(int_type c) override;
    pos_type seekoff(off_type off, std::ios_base::seekdir way, std::ios_base::openmode) override;
    pos_type seekpos(pos_type pos, std::ios_base::openmode) override;
    int sync() override;

private:
    File file_;
    FileOpenMode file_open_mode_;
    std::vector<char> buffer_;
    const std::size_t initial_buffer_size_;
};

class FileStream : public std::iostream {
public:
    FileStream();

protected:
    FileStdStreamBuf stream_buffer_;
    bool logging_enabled_;
};

class OutputFileStream : public FileStream {
public:
    OutputFileStream();
};
BEDROCK_STATIC_ASSERT_SIZE(OutputFileStream, 0x128, 0x130);
}  // namespace Core
