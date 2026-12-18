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

#include <string>
#include <utility>

#include "endstone/check.h"
#include "endstone/util/pointers.h"

namespace endstone {

class Permissible;
class PermissionAttachment;

/**
 * @brief Holds information on a permission and which PermissionAttachment provides it.
 */
class PermissionAttachmentInfo {

public:
    PermissionAttachmentInfo(const NotNull<Permissible> &permissible, std::string permission,
                             const Nullable<PermissionAttachment> &attachment, bool value)
        : permissible_(permissible), permission_(std::move(permission)), attachment_(attachment), value_(value)
    {
    }

    /**
     * Gets the permissible this is attached to
     *
     * @return Permissible this permission is for
     * @throws std::runtime_error if the permissible this permission is for no longer exists
     */
    [[nodiscard]] NotNull<Permissible> getPermissible() const
    {
        const auto permissible = permissible_.get();
        Preconditions::checkState(permissible != nullptr, "Permissible no longer present.");
        return permissible.value();
    }

    /**
     * Gets the permission being set
     *
     * @return Name of the permission
     */
    [[nodiscard]] std::string getPermission() const { return permission_; }

    /**
     * Gets the attachment providing this permission. This may be null for default permissions (usually parent
     * permissions).
     *
     * @return Attachment
     */
    [[nodiscard]] Nullable<PermissionAttachment> getAttachment() const { return attachment_; }

    /**
     * Gets the value of this permission
     *
     * @return Value of the permission
     */
    [[nodiscard]] bool getValue() const { return value_; }

private:
    WeakReference<Permissible> permissible_;
    std::string permission_;
    Nullable<PermissionAttachment> attachment_;
    bool value_;
};

}  // namespace endstone
