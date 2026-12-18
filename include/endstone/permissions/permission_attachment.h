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

#include <algorithm>
#include <functional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

#include "endstone/check.h"
#include "endstone/object.h"
#include "endstone/permissions/permissible.h"
#include "endstone/permissions/permission.h"
#include "endstone/util/pointers.h"

namespace endstone {

using PermissionRemovedExecutor = std::function<void(const PermissionAttachment &)>;

/**
 * @brief Holds information about a permission attachment on a Permissible object.
 */
class PermissionAttachment : public Object {
public:
    PermissionAttachment(const NotNull<Plugin> &plugin, const NotNull<Permissible> &permissible)
        : permissible_(permissible), plugin_(plugin)
    {
    }

    /**
     * Gets the plugin responsible for this attachment
     *
     * @return Plugin responsible for this permission attachment
     * @throws std::runtime_error if the plugin responsible for this attachment no longer exists
     */
    [[nodiscard]] NotNull<Plugin> getPlugin() const
    {
        const auto plugin = plugin_.get();
        Preconditions::checkState(plugin != nullptr, "Plugin no longer present.");
        return plugin.value();
    }

    /**
     * Sets an executor to be called for when this attachment is removed from a Permissible. May be empty.
     *
     * @param ex Executor to be called when this is removed
     */
    void setRemovalCallback(PermissionRemovedExecutor ex) { removed_ = std::move(ex); }

    /**
     * Gets the class that was previously set to be called when this attachment was removed from a Permissible. May be
     * empty.
     *
     * @return Executor to be called when this is removed
     */
    [[nodiscard]] PermissionRemovedExecutor getRemovalCallback() const { return removed_; }

    /**
     * Gets the Permissible that this is attached to
     *
     * @return Permissible containing this attachment
     * @throws std::runtime_error if the permissible containing this attachment no longer exists
     */
    [[nodiscard]] NotNull<Permissible> getPermissible() const
    {
        const auto permissible = permissible_.get();
        Preconditions::checkState(permissible != nullptr, "Permissible no longer present.");
        return permissible.value();
    }

    /**
     * Gets a copy of all set permissions and values contained within this attachment.
     * This map may be modified but will not affect the attachment, as it is a copy.
     *
     * @return Copy of all permissions and values expressed by this attachment
     */
    [[nodiscard]] std::unordered_map<std::string, bool> getPermissions() const { return permissions_; }

    /**
     * Sets a permission to the given value, by its fully qualified name
     *
     * @param name Name of the permission
     * @param value New value of the permission
     */
    void setPermission(std::string name, bool value)
    {
        std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
        permissions_[name] = value;
        if (const auto permissible = permissible_.get()) {
            permissible->recalculatePermissions();
        }
    }

    /**
     * Sets a permission to the given value
     *
     * @param perm Permission to set
     * @param value New value of the permission
     */
    void setPermission(const NotNull<Permission> &perm, bool value) { setPermission(perm->getName(), value); }

    /**
     * Removes the specified permission from this attachment.
     * If the permission does not exist in this attachment, nothing will happen.
     *
     * @param name Name of the permission to remove
     */
    void unsetPermission(std::string name)
    {
        std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
        permissions_.erase(name);
        if (const auto permissible = permissible_.get()) {
            permissible->recalculatePermissions();
        }
    }

    /**
     * Removes the specified permission from this attachment.
     * If the permission does not exist in this attachment, nothing will happen.
     *
     * @param perm Permission to remove
     */
    void unsetPermission(const NotNull<Permission> &perm) { unsetPermission(perm->getName()); }

    /**
     * Removes this attachment from its registered Permissible
     *
     * @return true if the permissible was removed successfully, false if it did not exist
     */
    bool remove()
    {
        const auto permissible = permissible_.get();
        if (permissible == nullptr) {
            return false;
        }
        try {
            permissible->removeAttachment(*this);
            return true;
        }
        catch (const std::invalid_argument &) {
            return false;
        }
    }

    [[nodiscard]] ClassInfo getClassInfo() const override { return typeid(PermissionAttachment); }
    [[nodiscard]] bool isInstanceOf(ClassInfo target) const override
    {
        return target == typeid(PermissionAttachment) || target == typeid(Object);
    }

private:
    PermissionRemovedExecutor removed_;
    std::unordered_map<std::string, bool> permissions_;
    WeakReference<Permissible> permissible_;
    WeakReference<Plugin> plugin_;
};

}  // namespace endstone
