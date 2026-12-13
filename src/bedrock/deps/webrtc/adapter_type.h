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

namespace webrtc {

enum AdapterType : unsigned int {
    ADAPTER_TYPE_UNKNOWN = 0,
    ADAPTER_TYPE_ETHERNET = 1,
    ADAPTER_TYPE_WIFI = 2,
    ADAPTER_TYPE_CELLULAR = 4,
    ADAPTER_TYPE_VPN = 8,
    ADAPTER_TYPE_LOOPBACK = 16,
    ADAPTER_TYPE_ANY = 32,
    ADAPTER_TYPE_CELLULAR_2G = 64,
    ADAPTER_TYPE_CELLULAR_3G = 128,
    ADAPTER_TYPE_CELLULAR_4G = 256,
    ADAPTER_TYPE_CELLULAR_5G = 512,
};

}  // namespace webrtc
