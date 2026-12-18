// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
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

#include "endstone/core/permissions/permissible_base.h"

#include <memory>
#include <mutex>
#include <ranges>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include <entt/locator/locator.hpp>

#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/server.h"
#include "endstone/core/type.h"
#include "endstone/permissions/permission.h"
#include "endstone/permissions/permission_attachment_info.h"

namespace endstone::core {

PermissibleBase::PermissibleBase(Permissible *opable) : opable_(opable), parent_(opable ? *opable : *this) {}

PermissibleBase::~PermissibleBase()
{
    if (getPluginManager()) {
        // Ensure clearPermissions() is called during destruction to remove this object from the permission subscription
        // list and avoid dangling pointers. During server shutdown, if the plugin manager is already destroyed, this
        // step is safely skipped as no dangling pointers can occur.
        clearPermissions();
    }
}

PermissionLevel PermissibleBase::getPermissionLevel() const
{
    if (opable_) {
        return opable_->getPermissionLevel();
    }
    return PermissionLevel::Default;
}

bool PermissibleBase::isPermissionSet(std::string name) const
{
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    std::shared_lock lock(permissions_mtx_);
    return permissions_.contains(name);
}

bool PermissibleBase::isPermissionSet(const NotNull<Permission> &perm) const
{
    return isPermissionSet(perm->getName());
}

bool PermissibleBase::hasPermission(std::string name) const
{
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    {
        std::shared_lock lock(permissions_mtx_);
        if (const auto it = permissions_.find(name); it != permissions_.end()) {
            return it->second->getValue();
        }
    }

    if (const auto perm = getPluginManager()->getPermission(name)) {
        return hasPermission(perm->getDefault(), getCurrentPermissionLevel());
    }
    return hasPermission(Permission::DefaultPermission, getCurrentPermissionLevel());
}

bool PermissibleBase::hasPermission(const NotNull<Permission> &perm) const
{
    auto name = perm->getName();
    std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
    {
        std::shared_lock lock(permissions_mtx_);
        if (const auto it = permissions_.find(name); it != permissions_.end()) {
            return it->second->getValue();
        }
    }
    return hasPermission(perm->getDefault(), getCurrentPermissionLevel());
}

PermissionLevel PermissibleBase::getCurrentPermissionLevel() const
{
    if (entt::locator<EndstoneServer>::has_value() && !EndstoneServer::getInstance().isPrimaryThread()) {
        std::shared_lock lock(permissions_mtx_);
        return recalculated_level_;
    }
    return getPermissionLevel();
}

bool PermissibleBase::hasPermission(PermissionDefault default_value, PermissionLevel level)
{
    switch (default_value) {
    case PermissionDefault::True:
        return true;
    case PermissionDefault::False:
        return false;
    case PermissionDefault::Operator:
        return level >= PermissionLevel::Operator;
    case PermissionDefault::NotOperator:
        return level == PermissionLevel::Default;
    case PermissionDefault::Console:
        return level == PermissionLevel::Console;
    default:
        return false;
    }
}

NotNull<PermissionAttachment> PermissibleBase::addAttachment(const NotNull<Plugin> &plugin, const std::string &name,
                                                             bool value)
{
    const auto result = addAttachment(plugin);
    result->setPermission(name, value);
    recalculatePermissions();
    return result;
}

NotNull<PermissionAttachment> PermissibleBase::addAttachment(const NotNull<Plugin> &plugin)
{
    Preconditions::checkArgument(plugin->isEnabled(), "Plugin {} is disabled", plugin->getDescription().getFullName());

    const NotNull<PermissionAttachment> result = std::make_shared<PermissionAttachment>(plugin, parent_);
    {
        std::unique_lock lock(permissions_mtx_);
        attachments_.emplace_back(result);
    }
    recalculatePermissions();
    return result;
}

void PermissibleBase::removeAttachment(const NotNull<PermissionAttachment> &attachment)
{
    {
        std::unique_lock lock(permissions_mtx_);
        const auto it = std::ranges::find(attachments_, attachment);
        if (it == attachments_.end()) {
            const auto *sender = parent_.as<CommandSender>();
            Preconditions::checkArgument(false, "Given attachment is not part of Permissible object {}",
                                         sender ? sender->getName() : std::string("unknown"));
        }
        attachments_.erase(it);
    }
    if (const auto callback = attachment->getRemovalCallback()) {
        callback(*attachment);
    }
    recalculatePermissions();
}

void PermissibleBase::recalculatePermissions()
{
    std::unique_lock lock(permissions_mtx_);
    unsubscribeAndClearPermissions();
    if (!subscriber_) {
        subscriber_.emplace(parent_);
    }
    if (!entt::locator<EndstoneServer>::has_value() || EndstoneServer::getInstance().isPrimaryThread()) {
        recalculated_level_ = getPermissionLevel();
    }
    const auto defaults = getPluginManager()->getDefaultPermissions(recalculated_level_);
    getPluginManager()->subscribeToDefaultPerms(recalculated_level_, parent_);

    for (const auto &perm : defaults) {
        auto name = perm->getName();
        std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
        permissions_.insert_or_assign(name, std::make_shared<PermissionAttachmentInfo>(parent_, name, nullptr, true));
        getPluginManager()->subscribeToPermission(name, parent_);
        calculateChildPermissions(perm->getChildren(), false, nullptr);
    }

    for (const auto &attachment : attachments_) {
        calculateChildPermissions(attachment->getPermissions(), false, attachment);
    }
}

// NOLINTNEXTLINE(*-no-recursion)
void PermissibleBase::calculateChildPermissions(const std::unordered_map<std::string, bool> &children, bool invert,
                                                const Nullable<PermissionAttachment> &attachment)
{
    for (const auto &entry : children) {
        auto name = entry.first;

        const auto perm = getPluginManager()->getPermission(name);
        std::ranges::transform(name, name.begin(), [](unsigned char c) { return std::tolower(c); });
        bool value = entry.second ^ invert;

        permissions_.insert_or_assign(name,
                                      std::make_shared<PermissionAttachmentInfo>(parent_, name, attachment, value));
        getPluginManager()->subscribeToPermission(name, parent_);

        if (perm != nullptr) {
            calculateChildPermissions(perm->getChildren(), !value, attachment);
        }
    }
}

std::unordered_set<NotNull<PermissionAttachmentInfo>> PermissibleBase::getEffectivePermissions() const
{
    std::unordered_set<NotNull<PermissionAttachmentInfo>> result;
    std::shared_lock lock(permissions_mtx_);
    for (const auto &entry : permissions_) {
        result.insert(entry.second);
    }
    return result;
}

ClassInfo PermissibleBase::getClassInfo() const
{
    return typeid(Permissible);
}

bool PermissibleBase::isInstanceOf(ClassInfo target) const
{
    return core::isInstanceOf(*this, target);
}

void PermissibleBase::clearPermissions()
{
    std::unique_lock lock(permissions_mtx_);
    unsubscribeAndClearPermissions();
}

void PermissibleBase::unsubscribeAndClearPermissions()
{
    // Clear permissions
    if (subscriber_) {
        auto &plugin_manager = EndstoneServer::getInstance().getEndstonePluginManager();
        for (const auto &[name, perm] : permissions_) {
            plugin_manager.unsubscribeFromPermission(name, *subscriber_);
        }
        plugin_manager.unsubscribeFromDefaultPerms(PermissionLevel::Default, *subscriber_);
        plugin_manager.unsubscribeFromDefaultPerms(PermissionLevel::Operator, *subscriber_);
        plugin_manager.unsubscribeFromDefaultPerms(PermissionLevel::Console, *subscriber_);
    }
    permissions_.clear();
}

PluginManager *PermissibleBase::getPluginManager()
{
    if (entt::locator<EndstoneServer>::has_value()) {
        return &EndstoneServer::getInstance().getPluginManager();
    }
    return nullptr;
}

}  // namespace endstone::core
