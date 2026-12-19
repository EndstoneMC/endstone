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

#include "bedrock/server/commands/minecraft_commands.h"

#include <optional>
#include <string>

#include "bedrock/world/actor/actor.h"
#include "bedrock/world/actor/player/player.h"
#include "endstone/core/command/console_command_sender.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/player.h"
#include "endstone/core/server.h"
#include "endstone/event/command/unknown_command_event.h"
#include "endstone/event/player/player_command_event.h"
#include "endstone/event/server/server_command_event.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneEventFactory;
using endstone::core::EndstoneServer;

MCRESULT MinecraftCommands::executeCommand(CommandContext &ctx, bool suppress_output) const
{
    const auto &server = EndstoneServer::getInstance();
    const auto dispatch = [&server](const endstone::NotNull<endstone::CommandSender> &sender,
                                    std::string command_line) {
        if (server.dispatchCommand(sender, command_line)) {
            return MCRESULT_Success;
        }
        if (command_line.starts_with('/')) {
            command_line.erase(0, 1);
        }
        std::optional<endstone::Message> message =
            endstone::Translatable("commands.generic.unknown", {command_line.substr(0, command_line.find(' '))});
        if (server.getEndstonePluginManager().isEventRegistered<endstone::UnknownCommandEvent>()) {
            message =
                EndstoneEventFactory::call<endstone::UnknownCommandEvent>(sender, command_line, message)->getMessage();
        }
        if (message) {
            sender->sendErrorMessage(*message);
        }
        return MCRESULT_CommandNotFound;
    };
    switch (ctx.getCommandOrigin().getOriginType()) {
    case CommandOriginType::Player: {
        auto command_line = ctx.getCommand();
        const auto player = ctx.getCommandOrigin().getEntity()->getEndstoneActor<endstone::core::EndstonePlayer>();

        auto e = EndstoneEventFactory::call<endstone::PlayerCommandEvent>(player, command_line);
        if (e->isCancelled()) {
            return MCRESULT_CommandsDisabled;
        }

        command_line = e->getCommand();
        if (server.logCommands()) {
            server.getLogger().info("{} issued server command: {}", player->getName(), command_line);
        }
        return dispatch(player, command_line);
    }
    case CommandOriginType::DedicatedServer: {
        auto command_line = ctx.getCommand();
        const auto console = server.getCommandSender();

        auto e = EndstoneEventFactory::call<endstone::ServerCommandEvent>(console, command_line);
        if (e->isCancelled()) {
            return MCRESULT_CommandsDisabled;
        }

        command_line = e->getCommand();
        return dispatch(console, command_line);
    }
    default:
        break;
    }

    // For other types of sender we don't support yet, fallback to the original dispatching route
    return ENDSTONE_HOOK_CALL_ORIGINAL(&MinecraftCommands::executeCommand, this, ctx, suppress_output);
}
