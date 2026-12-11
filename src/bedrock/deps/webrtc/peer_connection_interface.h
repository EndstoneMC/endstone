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
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "bedrock/bedrock.h"
#include "bedrock/deps/webrtc/adapter_type.h"
#include "bedrock/deps/webrtc/crypto_options.h"
#include "bedrock/deps/webrtc/media_config.h"
#include "bedrock/deps/webrtc/scoped_refptr.h"
#include "bedrock/deps/webrtc/time_delta.h"

namespace webrtc {

class NetworkMask;
class RTCCertificate;
class StaticStunServer;
class TurnCustomizer;

enum PortPrunePolicy : int;
enum class SdpSemantics : int;
enum class VpnPreference : int;

class PeerConnectionInterface {
public:
    enum IceTransportsType : int;
    enum BundlePolicy : int;
    enum RtcpMuxPolicy : int;
    enum TcpCandidatePolicy : int;
    enum CandidateNetworkPolicy : int;
    enum ContinualGatheringPolicy : int;

    struct IceServer;

    struct PortAllocatorConfig {
        int min_port;
        int max_port;
        std::uint32_t flags;
    };

    struct RTCConfiguration {
        std::vector<IceServer> servers;
        IceTransportsType type;
        BundlePolicy bundle_policy;
        RtcpMuxPolicy rtcp_mux_policy;
        std::vector<scoped_refptr<RTCCertificate>> certificates;
        int ice_candidate_pool_size;
        bool disable_ipv6_on_wifi;
        int max_ipv6_networks;
        bool disable_link_local_networks;
        std::optional<int> screencast_min_bitrate;
        TcpCandidatePolicy tcp_candidate_policy;
        CandidateNetworkPolicy candidate_network_policy;
        int audio_jitter_buffer_max_packets;
        bool audio_jitter_buffer_fast_accelerate;
        int audio_jitter_buffer_min_delay_ms;
        int ice_connection_receiving_timeout;
        int ice_backup_candidate_pair_ping_interval;
        ContinualGatheringPolicy continual_gathering_policy;
        bool prioritize_most_likely_ice_candidate_pairs;
        MediaConfig media_config;
        bool prune_turn_ports;
        PortPrunePolicy turn_port_prune_policy;
        bool presume_writable_when_fully_relayed;
        bool enable_ice_renomination;
        bool redetermine_role_on_ice_restart;
        bool surface_ice_candidates_on_ice_transport_type_changed;
        std::optional<int> ice_check_interval_strong_connectivity;
        std::optional<int> ice_check_interval_weak_connectivity;
        std::optional<int> ice_check_min_interval;
        std::optional<int> ice_unwritable_timeout;
        std::optional<int> ice_unwritable_min_checks;
        std::optional<int> ice_inactive_timeout;
        std::optional<int> stun_candidate_keepalive_interval;
        TurnCustomizer *turn_customizer;
        std::optional<AdapterType> network_preference;
        SdpSemantics sdp_semantics;
        bool active_reset_srtp_params;
        CryptoOptions crypto_options;
        bool offer_extmap_allow_mixed;
        std::string turn_logging_id;
        bool enable_implicit_rollback;
        std::optional<int> report_usage_pattern_delay_ms;
        std::optional<int> stable_writable_connection_ping_interval_ms;
        VpnPreference vpn_preference;
        std::vector<NetworkMask> vpn_list;
        PortAllocatorConfig port_allocator_config;
        std::optional<TimeDelta> pacer_burst_interval;
        std::vector<std::shared_ptr<const StaticStunServer>> static_stun_servers;
    };
    // ...
};
BEDROCK_STATIC_ASSERT_SIZE(PeerConnectionInterface::RTCConfiguration, 416, 408);

}  // namespace webrtc
