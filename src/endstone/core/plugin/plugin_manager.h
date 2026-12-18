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

#pragma once

#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/identity.hpp>
#include <boost/multi_index/sequenced_index.hpp>
#include <boost/multi_index_container.hpp>

#include "endstone/event/handler_list.h"
#include "endstone/permissions/permission.h"
#include "endstone/permissions/permission_level.h"
#include "endstone/plugin/plugin_manager.h"
#include "endstone/server.h"

namespace endstone {
class PluginLoader;

namespace core {

class EndstonePluginManager : public PluginManager {
public:
    explicit EndstonePluginManager(Server &server);
    ~EndstonePluginManager() override;

    /** Plugin loading */
    void registerLoader(std::unique_ptr<PluginLoader> loader) override;
    [[nodiscard]] Nullable<Plugin> getPlugin(const std::string &name) const override;
    [[nodiscard]] std::vector<NotNull<Plugin>> getPlugins() const override;
    [[nodiscard]] bool isPluginEnabled(const std::string &name) const override;
    bool isPluginEnabled(const Nullable<Plugin> &plugin) const override;
    Nullable<Plugin> loadPlugin(std::string file) override;
    std::vector<NotNull<Plugin>> loadPlugins(std::string directory) override;
    std::vector<NotNull<Plugin>> loadPlugins(std::vector<std::string> files) override;
    void enablePlugin(const NotNull<Plugin> &plugin) const override;
    void enablePlugins() const override;
    // TODO(fixme): remove in v0.12, where enablePlugin registers commands through Server::getCommandMap
    void setBeforeEnable(std::function<void(const NotNull<Plugin> &)> before_enable);
    void disablePlugin(const NotNull<Plugin> &plugin) override;
    void disablePlugins() override;
    void clearPlugins() override;

    /** Event system */
    void callEvent(const NotNull<Event> &event) override;
    void registerEvent(std::string event, std::function<void(const NotNull<Event> &)> executor, EventPriority priority,
                       const NotNull<Plugin> &plugin, bool ignore_cancelled) override;
    [[nodiscard]] bool isEventRegistered(std::string_view event) const;

    template <typename EventType>
    [[nodiscard]] bool isEventRegistered() const
    {
        return isEventRegistered(EventType::NAME);
    }

    /** Permission system */
    [[nodiscard]] Nullable<Permission> getPermission(std::string name) const override;
    void addPermission(NotNull<Permission> perm) override;
    void removePermission(const NotNull<Permission> &perm) override;
    void removePermission(std::string name) override;
    [[nodiscard]] std::vector<NotNull<Permission>> getDefaultPermissions(PermissionLevel level) const override;
    void recalculatePermissionDefaults(const NotNull<Permission> &perm) override;
    void subscribeToPermission(std::string permission, const NotNull<Permissible> &permissible) override;
    void unsubscribeFromPermission(std::string permission, const NotNull<Permissible> &permissible) override;
    void unsubscribeFromPermission(std::string permission, const WeakReference<Permissible> &permissible);
    [[nodiscard]] std::unordered_set<NotNull<Permissible>> getPermissionSubscriptions(
        std::string permission) const override;
    void subscribeToDefaultPerms(PermissionLevel level, const NotNull<Permissible> &permissible) override;
    void unsubscribeFromDefaultPerms(PermissionLevel level, const NotNull<Permissible> &permissible) override;
    void unsubscribeFromDefaultPerms(PermissionLevel level, const WeakReference<Permissible> &permissible);
    [[nodiscard]] std::unordered_set<NotNull<Permissible>> getDefaultPermSubscriptions(
        PermissionLevel level) const override;
    [[nodiscard]] std::unordered_set<NotNull<Permission>> getPermissions() const override;

private:
    friend class EndstoneServer;

    template <typename T>
    using linked_hash_set = boost::multi_index::multi_index_container<
        T, boost::multi_index::indexed_by<
               boost::multi_index::sequenced<>,
               boost::multi_index::hashed_unique<boost::multi_index::identity<T>, std::hash<T>>>>;

    struct StringHash {
        using is_transparent = void;  // NOLINT(readability-identifier-naming)
        [[nodiscard]] std::size_t operator()(std::string_view name) const noexcept
        {
            return std::hash<std::string_view>{}(name);
        }
    };

    bool loadPlugin(const NotNull<Plugin> &plugin);
    std::vector<NotNull<Plugin>> loadPlugins(std::vector<NotNull<Plugin>>);
    void initPlugin(Plugin &plugin, PluginLoader &loader, const std::filesystem::path &base_folder);
    void calculatePermissionDefault(const NotNull<Permission> &perm);
    void dirtyPermissibles(PermissionLevel level) const;
    [[nodiscard]] PluginLoader *resolvePluginLoader(const std::string &file) const;
    Server &server_;
    std::function<void(const NotNull<Plugin> &)> before_enable_;
    std::vector<std::unique_ptr<PluginLoader>> plugin_loaders_;
    std::vector<NotNull<Plugin>> plugins_;
    std::unordered_map<std::string, NotNull<Plugin>> lookup_names_;
    std::unordered_map<std::string, HandlerList, StringHash, std::equal_to<>> event_handlers_;
    mutable std::shared_mutex event_handlers_mtx_;
    std::unordered_map<std::string, NotNull<Permission>> permissions_;
    std::unordered_map<PermissionLevel, linked_hash_set<NotNull<Permission>>> default_perms_;
    using Subscribers = std::map<WeakReference<Permissible>, bool, std::owner_less<WeakReference<Permissible>>>;
    std::unordered_map<std::string, Subscribers> perm_subs_;
    std::unordered_map<PermissionLevel, Subscribers> def_subs_;
    mutable std::mutex subs_mtx_;
};

}  // namespace core
}  // namespace endstone
