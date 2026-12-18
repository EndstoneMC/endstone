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

#include <stdexcept>
#include <string>
#include <vector>

#include "endstone/check.h"
#include "endstone/command/command.h"
#include "endstone/command/command_executor.h"
#include "endstone/plugin/plugin.h"
#include "endstone/util/pointers.h"

namespace endstone {

/**
 * @brief Represents a Command belonging to a Plugin.
 */
class PluginCommand : public Command {
public:
    PluginCommand(const Command &command, const NotNull<Plugin> &owner) : Command(command), owner_(owner) {}

    bool execute(NotNull<CommandSender> sender, const std::vector<std::string> &args) const override
    {
        const auto plugin = getPlugin();
        if (!plugin->isEnabled()) {
            sender->sendMessage("Cannot execute command '{}' in plugin {}. Plugin is disabled.", getName(),
                                plugin->getDescription().getFullName());
            return false;
        }

        if (!testPermission(sender)) {
            return true;
        }

        try {
            return getExecutor().onCommand(sender, *this, args);
        }
        catch (std::exception &e) {
            plugin->getLogger().error("Unhandled exception executing command '{}' in plugin {}", getName(),
                                      plugin->getDescription().getFullName());
            plugin->getLogger().error(e.what());
            sender->sendErrorMessage("An internal error occurred while attempting to perform this command");
            return false;
        }
    }

    /**
     * Sets the CommandExecutor to run when parsing this command
     *
     * @param executor New executor to run
     */
    virtual void setExecutor(const Nullable<CommandExecutor> &executor) { executor_ = executor; }

    /**
     * Gets the CommandExecutor associated with this command
     *
     * @return CommandExecutor object linked to this command
     */
    [[nodiscard]] virtual CommandExecutor &getExecutor() const
    {
        if (executor_) {
            return *executor_;
        }
        return *getPlugin();
    }

    /**
     * Gets the owner of this PluginCommand
     *
     * @return Plugin that owns this command
     * @throws std::runtime_error if the plugin that owns this command no longer exists
     */
    [[maybe_unused]] [[nodiscard]] NotNull<Plugin> getPlugin() const
    {
        const auto owner = owner_.get();
        Preconditions::checkState(owner != nullptr, "Plugin no longer present.");
        return owner.value();
    }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(PluginCommand); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(PluginCommand) || target == typeid(Command) || target == typeid(Object);
    }

private:
    WeakReference<Plugin> owner_;
    Nullable<CommandExecutor> executor_;
};
}  // namespace endstone
