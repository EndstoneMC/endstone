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

#include "endstone/core/command/command_origin_wrapper.h"

#include <utility>

#include "endstone/core/message.h"
#include "endstone/core/server.h"

namespace endstone::core {

CommandOriginWrapper::CommandOriginWrapper(const CommandOrigin &origin, std::weak_ptr<CommandOutput> output)
    : origin_(origin.clone()), output_(std::move(output))
{
}

bool CommandOriginWrapper::isInstanceOf(ClassInfo target) const
{
    return target == typeid(CommandOriginWrapper) || ServerCommandSender::isInstanceOf(target);
}

void CommandOriginWrapper::sendMessage(const Message &message) const
{
    auto send = [weak_output = output_, message] {
        const auto output = weak_output.lock();
        if (!output) {
            return;
        }
        const auto tr = EndstoneMessage::toTranslatable(message);
        std::vector<CommandOutputParameter> params;
        for (const auto &param : tr.getParameters()) {
            params.emplace_back(param);
        }
        output->forceOutput(tr.getText(), params);
    };
    if (!EndstoneServer::getInstance().deferToServerThread(send)) {
        send();
    }
}

void CommandOriginWrapper::sendErrorMessage(const Message &message) const
{
    auto send = [weak_output = output_, message] {
        const auto output = weak_output.lock();
        if (!output) {
            return;
        }
        const auto tr = EndstoneMessage::toTranslatable(message);
        std::vector<CommandOutputParameter> params;
        for (const auto &param : tr.getParameters()) {
            params.emplace_back(param);
        }
        output->error(tr.getText(), params);
    };
    if (!EndstoneServer::getInstance().deferToServerThread(send)) {
        send();
    }
}

std::string CommandOriginWrapper::getName() const
{
    return origin_->getName();
}

PermissionLevel CommandOriginWrapper::getPermissionLevel() const
{
    if (origin_->getPermissionsLevel() >= CommandPermissionLevel::Host) {
        return PermissionLevel::Console;
    }
    if (origin_->getPermissionsLevel() > CommandPermissionLevel::Any) {
        return PermissionLevel::Operator;
    }
    return PermissionLevel::Default;
}

const CommandOrigin &CommandOriginWrapper::getOrigin() const
{
    return *origin_;
}
}  // namespace endstone::core
