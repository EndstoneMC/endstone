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

#include <functional>
#include <memory>
#include <unordered_map>
#include <utility>

#include <gsl/util>

#include "bedrock/bedrock.h"
#include "bedrock/core/string/string_hash.h"
#include "bedrock/core/utility/mc_result.h"
#include "bedrock/server/commands/command.h"
#include "bedrock/server/commands/command_context.h"
#include "bedrock/server/commands/command_output.h"
#include "bedrock/server/commands/command_registry.h"

class ILevel;
class Minecraft;
struct MinecraftCommandsArguments;

class ICommandsContextProvider {
public:
    virtual ~ICommandsContextProvider();
    virtual ILevel *getLevel() = 0;
    [[nodiscard]] virtual NetworkIdentifier getLocalNetworkId() const = 0;
    virtual void onCommandExecuted(MCRESULT, CommandOriginType, const std::string &, const std::string &) = 0;
};

class DefaultCommandsContextProvider : public ICommandsContextProvider {
public:
    explicit DefaultCommandsContextProvider(Minecraft &);

private:
    Minecraft &minecraft_;  // +8
};

class MinecraftCommands {
public:
    explicit MinecraftCommands(MinecraftCommandsArguments &&);

    virtual ~MinecraftCommands() = default;

    [[nodiscard]] CommandOutputSender &getOutputSender() const { return *output_sender_; }

    [[nodiscard]] CommandRegistry &getRegistry() const { return *registry_; }

    ENDSTONE_HOOK MCRESULT executeCommand(CommandContext &ctx, bool suppress_output) const;
    Command *compileCommand(HashedString const &command_str, CommandOrigin &origin, CurrentCmdVersion command_version,
                            std::function<void(const std::string &)> on_parser_error);
    // Endstone begins
    std::unique_ptr<Command> parseCommand(HashedString const &command_str, CommandOrigin &origin,
                                          CurrentCmdVersion command_version,
                                          std::function<void(const std::string &)> on_parser_error)
    {
        auto cached = compiled_command_map_.extract(command_str);
        const auto restore = gsl::finally([&] {
            if (cached) {
                compiled_command_map_.insert(std::move(cached));
            }
        });
        compileCommand(command_str, origin, command_version, std::move(on_parser_error));
        auto compiled = compiled_command_map_.extract(command_str);
        if (!compiled) {
            return nullptr;
        }
        return std::move(compiled.mapped());
    }
    // Endstone ends

    static CommandOutputType getOutputType(const CommandOrigin &origin);

private:
    ICommandsContextProvider &context_provider_;
    std::unique_ptr<CommandRegistry> registry_;
    std::unique_ptr<CommandOutputSender> output_sender_;
    CommandPermissionLevel op_permission_level_{CommandPermissionLevel::Admin};
    std::function<bool()> chat_permissions_callback_;
    std::unordered_map<HashedString, std::unique_ptr<Command>> compiled_command_map_;
    // ...
};
