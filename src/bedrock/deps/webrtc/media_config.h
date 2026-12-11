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

#include "bedrock/bedrock.h"

namespace webrtc {

struct MediaConfig {
    bool enable_dscp;
    bool stats_timestamp_with_environment_clock;
    struct Video {
        bool enable_cpu_adaptation;
        bool suspend_below_min_bitrate;
        bool enable_prerenderer_smoothing;
        bool periodic_alr_bandwidth_probing;
        bool experiment_cpu_load_estimator;
        int rtcp_report_interval_ms;
        bool enable_send_packet_batching;
    } video;
    struct Audio {
        int rtcp_report_interval_ms;
    } audio;
};
BEDROCK_STATIC_ASSERT_SIZE(MediaConfig, 24, 24);

}  // namespace webrtc
