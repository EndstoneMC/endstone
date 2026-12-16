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

#include "endstone/core/command/command_map.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <boost/algorithm/string.hpp>

#include "bedrock/locale/i18n.h"
#include "bedrock/server/commands/command_registry.h"
#include "bedrock/server/server_instance.h"
#include "endstone/core/command/command_usage_parser.h"
#include "endstone/core/command/defaults/ban_command.h"
#include "endstone/core/command/defaults/ban_ip_command.h"
#include "endstone/core/command/defaults/ban_list_command.h"
#include "endstone/core/command/defaults/pardon_command.h"
#include "endstone/core/command/defaults/pardon_ip_command.h"
#include "endstone/core/command/defaults/plugins_command.h"
#include "endstone/core/command/defaults/reload_command.h"
#include "endstone/core/command/defaults/restart_command.h"
#include "endstone/core/command/defaults/seed_command.h"
#include "endstone/core/command/defaults/status_command.h"
#include "endstone/core/command/defaults/version_command.h"
#include "endstone/core/command/minecraft_command_adapter.h"
#include "endstone/core/command/minecraft_command_wrapper.h"
#include "endstone/core/permissions/default_permissions.h"
#include "endstone/core/server.h"

namespace endstone::core {

EndstoneCommandMap::EndstoneCommandMap(EndstoneServer &server) : server_(server)
{
    setDefaultCommands();
}

void EndstoneCommandMap::attach()
{
    std::lock_guard lock(mutex_);
    unregisterCommand("reload");
    allowCommandsWithoutCheats();
    attached_ = true;

    for (const auto &command : std::exchange(deferred_commands_, {})) {
        std::erase_if(custom_commands_, [&](const auto &entry) { return entry.second.get() == command.get(); });
        if (!registerCommand(command)) {
            command->unregisterFrom(*this);
        }
    }
}

bool EndstoneCommandMap::registerDeferred(std::shared_ptr<Command> command)
{
    auto name = command->getName();
    if (getCommand(name) != nullptr) {
        server_.getLogger().error("Unable to register command '{}' as it already exists.", name);
        return false;
    }

    std::vector<std::string> pending_aliases;
    for (const auto &alias : command->getAliases()) {
        if (getCommand(alias) == nullptr) {
            pending_aliases.push_back(alias);
        }
    }

    custom_commands_.emplace(name, command);
    for (const auto &alias : pending_aliases) {
        custom_commands_.emplace(alias, command);
    }
    command->setAliases(pending_aliases);
    command->registerTo(*this);
    deferred_commands_.push_back(command);
    return true;
}

void EndstoneCommandMap::allowCommandsWithoutCheats()
{
    // Like Paper, permissions decide who may run a command, not whether the world has cheats on.
    auto &registry = getHandle().getRegistry();
    for (auto &signature : registry.signatures_ | std::views::values) {
        signature.flags |= CommandCheatFlag::NotCheat;
    }
    for (auto &value : registry.constrained_values_) {
        std::erase_if(value.constraints, [&](auto index) {
            return registry.semantic_constraints_[index] == SemanticConstraint::RequiresCheatsEnabled;
        });
    }
}

bool EndstoneCommandMap::dispatch(CommandSender &sender, std::string command_line) const
{
    if (!command_line.empty() && command_line[0] == '/') {
        // remove the leading slash if present
        command_line = command_line.substr(1);
    }

    // split the command line by space
    std::vector<std::string> args;
    split(args, command_line, boost::is_any_of(" "), boost::token_compress_on);
    if (args.empty()) {
        return false;
    }

    // get the command by name
    auto name = args[0];
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    const std::shared_ptr<Command> command = getCommand(name);
    if (!command) {
        sender.sendErrorMessage(Translatable("commands.generic.unknown", {args[0]}));
        return false;
    }

    if (!attached_) {
        try {
            return command->execute(sender, std::vector(args.begin() + 1, args.end()));
        }
        catch (const std::exception &e) {
            server_.getLogger().error("Unhandled exception executing '{}': {}", command_line, e.what());
            sender.sendErrorMessage("An internal error occurred while attempting to perform this command");
            return false;
        }
    }

    if (!custom_commands_.contains(name)) {
        // This is a vanilla command
        try {
            return static_cast<const MinecraftCommandWrapper &>(*command).dispatch(
                sender, name + command_line.substr(args[0].size()));
        }
        catch (const std::exception &e) {
            server_.getLogger().error("Unhandled exception executing '{}': {}", command_line, e.what());
            sender.sendErrorMessage("An internal error occurred while attempting to perform this command");
            return false;
        }
    }
    else {
        // This is a custom command
        const auto command_origin = MinecraftCommandWrapper::getCommandOrigin(sender);
        if (!command_origin) {
            sender.sendErrorMessage("Unsupported sender type!");
            return false;
        }
        const HashedString command_str{command_line};
        auto &compiled_commands = getHandle().compiled_command_map_;
        const auto cached = compiled_commands.contains(command_str);
        const auto *compiled = getHandle().compileCommand(  //
            command_str, *command_origin, CurrentCmdVersion::Latest,
            [&sender](auto const &err) { sender.sendErrorMessage(err); });
        if (!compiled) {
            return false;
        }
        std::unique_ptr<::Command> owned_command;
        if (!cached) {
            owned_command = std::move(compiled_commands.extract(command_str).mapped());
        }
        try {
            return command->execute(sender, static_cast<const MinecraftCommandAdapter *>(compiled)->args_);
        }
        catch (const std::exception &e) {
            server_.getLogger().error("Unhandled exception executing '{}': {}", command_line, e.what());
            sender.sendErrorMessage("An internal error occurred while attempting to perform this command");
            return false;
        }
    }
}

void EndstoneCommandMap::clearCommands()
{
    std::lock_guard lock(mutex_);
    for (const auto &command : custom_commands_ | std::views::values) {
        command->unregisterFrom(*this);
        if (attached_) {
            unregisterCommand(command->getName());
        }
    }
    custom_commands_.clear();
    deferred_commands_.clear();
    setDefaultCommands();
}

std::shared_ptr<Command> EndstoneCommandMap::getCommand(std::string name) const
{
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    // Try to find the custom command we've registered
    if (const auto it = custom_commands_.find(name); it != custom_commands_.end()) {
        return it->second;
    }

    if (!attached_) {
        return nullptr;
    }

    // Custom command not found, let's find it in CommandRegistry
    const auto &registry = getHandle().getRegistry();
    if (const auto *signature = registry.findCommand(name)) {
        auto command = std::make_shared<MinecraftCommandWrapper>(getHandle(), *signature);
        command->registerTo(*this);
        return command;
    }
    return nullptr;
}

MinecraftCommands &EndstoneCommandMap::getHandle() const
{
    return server_.getServer().getMinecraft()->getCommands();
}

void EndstoneCommandMap::setDefaultCommands()
{
    registerCommand<BanCommand>();
    registerCommand<BanIpCommand>();
    registerCommand<BanListCommand>();
    registerCommand<PardonCommand>();
    registerCommand<PardonIpCommand>();
    registerCommand<PluginsCommand>();
    registerCommand<ReloadCommand>();
    registerCommand<RestartCommand>();
    registerCommand<SeedCommand>();
    registerCommand<StatusCommand>();
    registerCommand<VersionCommand>();
}

void EndstoneCommandMap::setPluginNames()
{
    const auto plugins = server_.getPluginManager().getPlugins();
    std::vector<std::string> plugin_names;
    for (const auto &plugin : plugins) {
        auto name = plugin->getName();
        std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
        plugin_names.emplace_back(name);
    }
    clearEnumValues("PluginName");
    getHandle().getRegistry().addEnumValues("PluginName", plugin_names);
}

void EndstoneCommandMap::unregisterCommand(std::string name)
{
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    auto &registry = getHandle().getRegistry();
    const auto *signature = registry.findCommand(name);
    if (!signature) {
        return;
    }

    // Remove enums introduced by custom commands
    if (const auto it = custom_enums_.find(name); it != custom_enums_.end()) {
        for (const auto &enum_name : it->second) {
            clearEnumValues(enum_name);
        }
        custom_enums_.erase(it);
    }

    // TODO: remove enum value constraints for name in enum name CommandName

    // Remove aliases
    for (auto it = registry.aliases_.begin(); it != registry.aliases_.end();) {
        if (it->second == name) {
            const auto &alias = it->first;
            removeEnumValueFromExisting("CommandName", alias);
            removeEnumValueFromExisting("CommandAliases", alias);
            it = registry.aliases_.erase(it);
        }
        else {
            ++it;
        }
    }

    // Remove name from CommandName
    removeEnumValueFromExisting("CommandName", name);

    // Remove command signature
    registry.signatures_.erase(name);
}

void EndstoneCommandMap::clearEnumValues(const std::string &enum_name)
{
    auto &registry = getHandle().getRegistry();
    if (!registry.enum_lookup_.contains(enum_name)) {
        return;
    }

    const auto enum_index = registry.enum_lookup_.at(enum_name);
    auto &enum_data = registry.enums_.at(enum_index);
    enum_data.values.clear();
}

void EndstoneCommandMap::removeEnumValueFromExisting(const std::string &enum_name, const std::string &enum_value)
{
    auto &registry = getHandle().getRegistry();
    if (!registry.enum_lookup_.contains(enum_name) || !registry.enum_value_lookup_.contains(enum_value)) {
        return;
    }

    const auto enum_index = registry.enum_lookup_.at(enum_name);
    const auto enum_value_index = registry.enum_value_lookup_.at(enum_value);

    auto &enum_data = registry.enums_.at(enum_index);
    for (auto it = enum_data.values.begin(); it != enum_data.values.end();) {
        if (it->first == enum_value_index) {
            it = enum_data.values.erase(it);
        }
        else {
            ++it;
        }
    }
}

bool EndstoneCommandMap::registerCommand(std::shared_ptr<Command> command)
{
    std::lock_guard lock(mutex_);

    if (!command) {
        server_.getLogger().error("Unable to register a null command.");
        return false;
    }

    if (!attached_) {
        return registerDeferred(std::move(command));
    }

    auto &registry = getHandle().getRegistry();

    // Check if the command name is available
    auto name = command->getName();
    if (getCommand(name) != nullptr) {
        server_.getLogger().error("Unable to register command '{}' as it already exists.", name);
        return false;  // the name was registered and is not an alias, we don't replace it
    }

    // Check for available aliases
    std::vector<std::string> pending_aliases;
    for (const auto &alias : command->getAliases()) {
        if (getCommand(alias) == nullptr) {
            pending_aliases.push_back(alias);
        }
    }

    // Check for available usages
    auto usages = command->getUsages();
    if (usages.empty()) {
        usages.push_back("/" + name);
    }
    std::vector<std::vector<CommandParameterData>> pending_param_data;
    std::vector<std::string> created_enums;
    for (const auto &usage : usages) {
        auto parser = CommandUsageParser(usage);
        auto result = parser.parse();
        if (!result.has_value()) {
            server_.getLogger().error("Error occurred when parsing usage '{}'. {}", usage, result.error());
            continue;
        }

        auto &[command_name, parameters] = result.value();
        if (command_name != name) {
            server_.getLogger().warning("Unexpected command name '{}' in usage '{}', do you mean '{}'?", command_name,
                                        usage, name);
        }

        bool success = true;
        std::vector<CommandParameterData> param_data;
        std::vector<std::string> usage_enums;
        for (const auto &parameter : parameters) {
            auto data = CommandParameterData({0}, &CommandRegistry::ParseRuleFor<MinecraftCommandAdapter>::instance,
                                             parameter.name.c_str(), CommandParameterDataType::Basic, nullptr, nullptr,
                                             0, parameter.optional, -1);

            if (parameter.is_enum) {
                const auto &enum_name = parameter.type;

                // Add suffix if the enum already exists
                std::string enum_name_final = enum_name;
                int i = 0;
                while (true) {
                    const auto it = registry.enum_lookup_.find(enum_name_final);
                    if (it == registry.enum_lookup_.end()) {
                        break;
                    }
                    const auto enum_index = it->second;
                    if (registry.enums_.at(enum_index).values.empty()) {
                        break;
                    }
                    enum_name_final = std::format("{}_{}", enum_name, ++i);
                }
                if (enum_name_final != enum_name) {
                    server_.getLogger().warning("Enum '{}' already exists, '{}' will be registered instead.", enum_name,
                                                enum_name_final);
                }

                // Add enum
                auto symbol = registry.addEnumValues(enum_name_final, parameter.values);
                usage_enums.push_back(enum_name_final);

                // Check if the enum has been added
                auto it = registry.enum_lookup_.find(enum_name_final);
                if (it == registry.enum_lookup_.end()) {
                    server_.getLogger().error("Unable to register enum '{}'.", enum_name_final);
                    throw std::runtime_error("Unreachable");
                }
                data.param_type = CommandParameterDataType::Enum;
                data.enum_name_or_postfix = it->first.c_str();
                data.enum_or_postfix_symbol = symbol;
                data.options = CommandParameterOption::EnumAutocompleteExpansion;
            }
            else if (parameter.type == "bool") {
                static auto enum_index = registry.enum_lookup_.at("Boolean");
                data.param_type = CommandParameterDataType::Enum;
                data.enum_name_or_postfix = "Boolean";
                data.enum_or_postfix_symbol = CommandRegistry::Symbol::fromEnumIndex(enum_index).value();
            }
            else if (parameter.type == "block") {
                static auto enum_index = registry.enum_lookup_.at("Block");
                data.param_type = CommandParameterDataType::Enum;
                data.enum_name_or_postfix = "Block";
                data.enum_or_postfix_symbol = CommandRegistry::Symbol::fromEnumIndex(enum_index).value();
            }
            else if (parameter.type == "entity_type") {
                static auto enum_index = registry.enum_lookup_.at("EntityType");
                data.param_type = CommandParameterDataType::Enum;
                data.enum_name_or_postfix = "EntityType";
                data.enum_or_postfix_symbol = CommandRegistry::Symbol::fromEnumIndex(enum_index).value();
            }
            else {
                if (parameter.type == "message" && (&parameter != &parameters.back())) {
                    server_.getLogger().error(
                        "Unable to register command '{}'. Argument '{}' of 'message' type must be "
                        "the last argument in usage '{}'.",
                        name, parameter.name, usage);
                    success = false;
                    break;
                }

                auto it = TYPE_SYMBOLS.find(std::string(parameter.type));
                if (it == TYPE_SYMBOLS.end()) {
                    server_.getLogger().error("Unable to register command '{}'. Unsupported type '{}' in usage '{}'.",
                                              name, parameter.type, usage);
                    success = false;
                    break;  // early stop if any of the param in the usage is invalid
                }
                data.chained_subcommand_symbol = std::to_underlying(it->second);
            }
            param_data.push_back(data);
        }

        if (success) {
            if (!parameters.empty() && !parameters.back().is_enum && parameters.back().type == "message") {
                auto required = param_data;
                for (auto &data : required) {
                    data.is_optional = false;
                }
                for (std::size_t i = 0; i + 1 < param_data.size(); ++i) {
                    if (param_data[i].is_optional) {
                        pending_param_data.emplace_back(required.begin(), required.begin() + i);
                    }
                }
                param_data = std::move(required);
            }
            pending_param_data.push_back(param_data);
            created_enums.insert(created_enums.end(), usage_enums.begin(), usage_enums.end());
        }
        else {
            for (const auto &enum_name : usage_enums) {
                clearEnumValues(enum_name);
            }
        }
    }

    if (pending_param_data.empty()) {
        server_.getLogger().info("Unable to register command '{}': no valid usage", name);
        return false;
    }

    // Actual registration starts from here
    registry.registerCommand(name, command->getDescription().c_str(), CommandPermissionLevel::Any,
                             CommandCheatFlag::NotCheat, CommandUsageFlag::Normal);
    custom_commands_.emplace(name, command);
    auto enum_key = name;
    std::ranges::transform(enum_key, enum_key.begin(), [](unsigned char c) { return std::tolower(c); });
    custom_enums_[enum_key] = std::move(created_enums);
    for (const auto &alias : pending_aliases) {
        registry.registerAlias(name, alias);
        custom_commands_.emplace(alias, command);
    }
    for (const auto &param_data : pending_param_data) {
        registry.registerOverload<MinecraftCommandAdapter>(name.c_str(), {1, INT_MAX}, param_data);
    }

    command->setAliases(pending_aliases);
    command->registerTo(*this);
    return true;
}

const std::unordered_map<std::string, CommandRegistry::HardNonTerminal> EndstoneCommandMap::TYPE_SYMBOLS = {
    {"int", CommandRegistry::HardNonTerminal::Int},
    {"float", CommandRegistry::HardNonTerminal::Val},
    {"actor", CommandRegistry::HardNonTerminal::Selection},
    {"entity", CommandRegistry::HardNonTerminal::Selection},
    {"player", CommandRegistry::HardNonTerminal::Selection},
    {"target", CommandRegistry::HardNonTerminal::Selection},
    {"string", CommandRegistry::HardNonTerminal::Id},
    {"str", CommandRegistry::HardNonTerminal::Id},
    {"block_pos", CommandRegistry::HardNonTerminal::Position},
    {"vec3i", CommandRegistry::HardNonTerminal::Position},
    {"pos", CommandRegistry::HardNonTerminal::PositionFloat},
    {"vec3", CommandRegistry::HardNonTerminal::PositionFloat},
    {"vec3f", CommandRegistry::HardNonTerminal::PositionFloat},
    {"message", CommandRegistry::HardNonTerminal::MessageRoot},
    {"json", CommandRegistry::HardNonTerminal::JsonObject},
    {"block_states", CommandRegistry::HardNonTerminal::BlockStateArray},
};

}  // namespace endstone::core
