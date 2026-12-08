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
#include <vector>

#include "bedrock/app_platform_listener.h"
#include "bedrock/core/file/storage_area_state_listener.h"
#include "bedrock/core/threading/spsc_queue.h"
#include "bedrock/core/utility/service_locator.h"
#include "bedrock/network/loopback_packet_sender.h"
#include "bedrock/platform/threading/condition_variable.h"
#include "bedrock/platform/threading/thread.h"
#include "bedrock/scripting/server_script_manager.h"
#include "bedrock/server/server_initialization.h"
#include "bedrock/util/timer.h"
#include "bedrock/world/events/server_instance_event_coordinator.h"
#include "bedrock/world/game_callbacks.h"
#include "bedrock/world/game_session.h"
#include "bedrock/world/minecraft.h"

struct ServerInstanceArguments;
struct ServerInstanceInitArguments;

class ServerInstance : public Bedrock::EnableNonOwnerReferences,
                       public AppPlatformListener,
                       public GameCallbacks,
                       public Core::StorageAreaStateListener {
public:
    ENDSTONE_HOOK ServerInitialization::ServerInitResult initializeServer(ServerInstanceInitArguments &&args);
    explicit ServerInstance(ServerInstanceArguments &&);
    enum InstanceState : unsigned int {
        // TODO(fixme): check the name
        Unknown0 = 0,
        Running = 1,
        Suspended = 2,
        WaitingLeaveGame = 3,
        Stopped = 4,
        NotStarted = 5,
    };

    Minecraft *getMinecraft();
    ServerNetworkSystem &getNetwork();
    PacketSender &getPacketSender();
    Bedrock::NotNullNonOwnerPtr<ServerInstanceEventCoordinator> getEventCoordinator();

public:
    std::chrono::steady_clock::time_point last_sync_time;

private:
    friend class endstone::core::EndstoneServer;
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown0_;
    const bool is_dedicated_server_;
    std::unique_ptr<Minecraft> minecraft_;
    std::shared_ptr<ServerNetworkSystem> network_;
    std::unique_ptr<LoopbackPacketSender> packet_sender_;
    std::unique_ptr<Timer> sim_timer_;
    std::unique_ptr<Timer> real_timer_;
    std::unique_ptr<Scheduler> scheduler_;
    LevelStorage *storage_;
    // TODO(fixme): check the name
    std::shared_ptr<std::uint64_t> unknown1_;
    std::atomic_bool in_update_;
    std::atomic<int> write_ref_counter_;
    std::atomic_bool thread_should_join_;
    Bedrock::Threading::Mutex mutex_destruction_;
    Bedrock::NotNullNonOwnerPtr<ServerInstanceEventCoordinator> event_coordinator_;
    std::atomic<InstanceState> instance_state_;
    Bedrock::Threading::Thread server_instance_thread_;
    Bedrock::Threading::Mutex resume_mutex_;
    Bedrock::Threading::ConditionVariable resume_signal_;
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown2_;
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown3_;
    std::unique_ptr<Scripting::RegistryManager> script_registry_manager_;
    std::unique_ptr<ServerScriptManager> server_script_manager_;
    std::function<void(const char *)> script_watchdog_critical_error_callback_;
    std::function<void(Connection::DisconnectFailReason, const char *)> unrecoverable_error_callback_;
    bool handled_level_corruption_;
    std::unique_ptr<TextFilteringProcessor> text_filtering_processor_;
    std::chrono::microseconds wakeup_interval_;
    std::string level_id_;
    std::string server_name_;
    std::unique_ptr<WorldSessionEndPoint> world_session_end_point_;
    std::shared_ptr<Core::FileStorageArea> storage_area_for_level_;
    std::shared_ptr<ItemRegistry> server_item_registry_;
    bool enable_item_stack_net_manager_;
    bool enable_realms_stories_;
    bool flagged_for_early_destruction_;
    // TODO(fixme): check the name
    std::shared_ptr<ServiceRegistrationToken<ServerInstance>> service_registration_token_;
    bool has_scheduled_leave_game_;
    std::optional<std::vector<WorldSaveAndExitPackTelemetryData>> world_save_and_exit_pack_telemetry_;
    bool critical_disk_error_telemetry_sent_;
    std::unique_ptr<Editor::IEditorManager> editor_manager_;
    Bedrock::NotNullNonOwnerPtr<cereal::ReflectionCtx> cereal_context_;
    std::unique_ptr<LinkedAssetValidator> linked_asset_validator_;
    // ...
};
