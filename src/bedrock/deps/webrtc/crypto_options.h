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

#include <cstdint>
#include <vector>

#include "bedrock/bedrock.h"

namespace webrtc {

struct CryptoOptions {
    struct Srtp {
        bool enable_gcm_crypto_suites;
        bool enable_aes128_sha1_32_crypto_cipher;
        bool enable_aes128_sha1_80_crypto_cipher;
        bool enable_encrypted_rtp_header_extensions;
    } srtp;
    struct SFrame {
        bool require_frame_encryption;
    } sframe;
    class EphemeralKeyExchangeCipherGroups {
    private:
        std::vector<std::uint16_t> enabled_;
    } ephemeral_key_exchange_cipher_groups;
};
BEDROCK_STATIC_ASSERT_SIZE(CryptoOptions, 32, 32);

}  // namespace webrtc
