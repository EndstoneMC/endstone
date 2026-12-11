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

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>

#include "bedrock/bedrock.h"
#include "bedrock/core/utility/pub_sub/subscription.h"
#include "bedrock/deps/nethernet/context.h"
#include "bedrock/deps/nethernet/events.h"
#include "bedrock/deps/nethernet/nethernet_transport.h"
#include "bedrock/deps/nethernet/network_id.h"
#include "bedrock/deps/webrtc/peer_connection_interface.h"
#include "bedrock/deps/webrtc/scoped_refptr.h"
#include "bedrock/deps/webrtc/scoped_task_safety_detached.h"
#include "bedrock/platform/result.h"

namespace endstone::core {
class EndstoneServer;
}

class ServerInstanceLifecycleListener;

namespace webrtc {
class PeerConnectionFactory;
}

namespace NetherNet {

class NetworkSessionManager;

enum class SignalingChannelId {
    WebSocket = 0,
    Lan = 1,
};

class SimpleNetworkInterfaceImpl : ContextProxy,
                                   public INetherNetTransportInterface,
                                   public ISignalingEventHandler,
                                   public ILanEventHandler {
public:
    ~SimpleNetworkInterfaceImpl() override;

private:
    ENDSTONE_HOOK void ReceiveFromSignalingChannel(NetworkID from, std::string_view message,
                                                   SignalingChannelId source_channel);

    std::atomic<unsigned int> ref_;
    INetherNetTransportInterfaceCallbacks *callbacks_;
    NetworkID network_id_;
    std::unique_ptr<NetworkSessionManager> network_session_manager_;
    webrtc::scoped_refptr<webrtc::PeerConnectionFactory> peer_connection_factory_;
    std::mutex api_level_mutex_;
    std::mutex rtc_config_mutex_;
    webrtc::PeerConnectionInterface::RTCConfiguration rtc_config_;
    std::atomic_bool disable_lan_signaling_;
    std::atomic_bool disable_trickle_ice_;
    const SctpOptions sctp_options_;
    std::shared_ptr<ISignalingInterface> signaling_interface_;
    Bedrock::PubSub::Subscription signaling_subscription_;
    Bedrock::PubSub::Subscription lan_subscription_;
    webrtc::ScopedTaskSafetyDetached safe_capture_;
    std::chrono::seconds negotiation_timeout_;

    friend class TransportFactoryImpl;
    friend class endstone::core::EndstoneServer;
    friend class ::ServerInstanceLifecycleListener;
};
BEDROCK_STATIC_ASSERT_SIZE(SimpleNetworkInterfaceImpl, 840, 752);

}  // namespace NetherNet
