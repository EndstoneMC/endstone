from __future__ import annotations

import glob
import importlib
import os
import os.path
import shutil
import site
import subprocess
import sys
import traceback
import warnings
from pathlib import Path

import pkginfo
from importlib_metadata import EntryPoint, distribution, entry_points, metadata

from endstone import Server
from endstone.command import Command
from endstone.permissions import Permission, PermissionDefault
from endstone.plugin import Plugin, PluginDescription, PluginLoader, PluginLoadOrder

__all__ = ["PythonPluginLoader"]

warnings.simplefilter(action="always", category=FutureWarning)


def find_python() -> Path:
    paths = []
    if os.environ.get("ENDSTONE_PYTHON_EXECUTABLE", None) is not None:
        paths.append(os.environ["ENDSTONE_PYTHON_EXECUTABLE"])

    if sys.platform == "win32":
        paths.append(os.path.join(sys.base_prefix, "python.exe"))
    else:
        paths.append(
            os.path.join(sys.base_prefix, "bin", "python" + f"{sys.version_info.major}.{sys.version_info.minor}")
        )
        paths.append(os.path.join(sys.base_prefix, "bin", "python" + f"{sys.version_info.major}"))
        paths.append(os.path.join(sys.base_prefix, "bin", "python"))

    # Dedup while preserving order
    seen = set()
    ordered = []
    for path in paths:
        path = Path(path).resolve()
        if path not in seen:
            seen.add(path)
            ordered.append(path)

    for path in ordered:
        if path.is_file():
            return path

    raise RuntimeError(f"Unable to find Python executable. Attempted paths: {ordered}")


def _build_commands(commands: dict) -> list[Command]:
    results = []
    for name, command in commands.items():
        command = Command(name, **command)
        results.append(command)
    return results


def _build_permissions(permissions: dict, default_permission: PermissionDefault | None) -> list[Permission]:
    results = []
    for name, permission in permissions.items():
        if "default" in permission:
            value = permission["default"]
            if isinstance(value, bool):
                permission["default"] = PermissionDefault.TRUE if value else PermissionDefault.FALSE
            elif isinstance(value, str):
                permission["default"] = PermissionDefault.__members__[value.strip().replace(" ", "_").upper()]
            elif not isinstance(value, PermissionDefault):
                raise TypeError(f"Invalid value for default permission: {value}")
        elif default_permission is not None:
            permission["default"] = default_permission

        permission = Permission(name, **permission)
        results.append(permission)
    return results


sys.executable = str(find_python())
sys._base_executable = sys.executable


class PythonPluginLoader(PluginLoader):
    SUPPORTED_API = ["0.5", "0.6", "0.7", "0.8", "0.9", "0.10", "0.11"]

    def __init__(self, server: Server):
        PluginLoader.__init__(self, server)
        self._invalidate_caches()
        self._plugins = []

    def _invalidate_caches(self):
        importlib.invalidate_caches()
        for module in list(sys.modules.keys()):
            if module.startswith("endstone_"):
                del sys.modules[module]

        self._prefix = os.path.join("plugins", ".local")
        for site_dir in site.getsitepackages(prefixes=[self._prefix]):
            site.addsitedir(site_dir)
            if (
                os.path.exists(site_dir)
                and os.path.commonpath([site_dir, self._prefix]) == self._prefix
                and site_dir != self._prefix
            ):
                for directory in os.listdir(site_dir):
                    if not os.path.isdir(os.path.join(site_dir, directory)):
                        continue
                    if directory.startswith("endstone_") or directory.startswith("~"):
                        shutil.rmtree(os.path.join(site_dir, directory))

    def load_plugin(self, file: str) -> Plugin | None:
        env = os.environ.copy()
        env.pop("LD_PRELOAD", "")

        dist_name = pkginfo.Wheel(file).name
        subprocess.run(
            [
                sys.executable,
                "-m",
                "pip",
                "install",
                file,
                "--prefix",
                self._prefix,
                "--quiet",
                "--no-warn-script-location",
                "--disable-pip-version-check",
            ],
            env=env,
            stdin=subprocess.DEVNULL,
        )
        importlib.invalidate_caches()
        for site_dir in site.getsitepackages(prefixes=[self._prefix]):
            site.addsitedir(site_dir)

        eps = distribution(dist_name).entry_points.select(group="endstone")
        for ep in eps:
            plugin = self._load_plugin_from_ep(ep)
            if plugin:
                return plugin

        return None

    def load_plugins(self, directory: str) -> list[Plugin]:
        loaded_plugins = []

        if not self._plugins:
            eps = entry_points(group="endstone")
            for ep in eps:
                plugin = self._load_plugin_from_ep(ep)
                if plugin:
                    loaded_plugins.append(plugin)

        for file in glob.glob(os.path.join(directory, "*.whl")):
            plugin = self.load_plugin(file)
            if plugin:
                loaded_plugins.append(plugin)

        return loaded_plugins

    def _load_plugin_from_ep(self, ep: EntryPoint) -> Plugin | None:
        # enforce naming convention
        if not ep.dist.name.replace("_", "-").startswith("endstone-"):
            self.server.logger.error(
                f"Error occurred when trying to load plugin from entry point '{ep.name}': Invalid name."
            )
            self.server.logger.error(
                f"The name of distribution ({ep.dist.name}) does not start with 'endstone-' or 'endstone_'."
            )
            return None

        dist_name = "endstone-" + ep.name.replace("_", "-")
        if ep.dist.name.replace("_", "-") != dist_name:
            self.server.logger.error(
                f"Error occurred when trying to load plugin from entry point '{ep.name}': Invalid name."
            )
            self.server.logger.error("You need to make **ONE** of the following changes.")
            self.server.logger.error(
                f"* If you intend to use the current entry point name ({ep.name}), "
                f"please change the distribution name from '{ep.dist.name}' to '{dist_name}'."
            )
            self.server.logger.error(
                f"* If not, please change the entry point name from '{ep.name}' to '{ep.dist.name[9:]}'."
            )
            return None

        # get distribution metadata
        try:
            plugin_metadata = metadata(ep.dist.name).json
            cls = ep.load()
        except BaseException as e:
            self.server.logger.error(f"Error occurred when trying to load plugin from entry point '{ep.name}':")
            self.server.logger.error("".join(traceback.format_exception(e)))
            return None

        # prepare plugin description
        cls_attr = dict(cls.__dict__)
        name = ep.name.replace("-", "_")
        cls_attr.pop("name", None)  # ignore name from class attrs; always use the entry point name
        version = cls_attr.pop("version", plugin_metadata["version"])

        api_version = cls_attr.pop("api_version", None)
        if api_version is None:
            self.server.logger.warning(
                f"Plugin '{name}' does not specify an API version. This may prevent the plugin from loading in "
                f"future releases."
            )
        elif api_version not in self.SUPPORTED_API:
            self.server.logger.error(
                f"Error occurred when trying to load plugin '{name}': plugin was designed for API version: "
                f"{api_version} which is not compatible with this server."
            )
            return None

        load = cls_attr.pop("load", None)
        if load is not None:
            if isinstance(load, str):
                load = PluginLoadOrder.__members__[load.strip().replace(" ", "_").upper()]
            elif not isinstance(load, PluginLoadOrder):
                raise TypeError(f"Invalid value for load order: {load}")

        description = cls_attr.pop("description", plugin_metadata.get("summary", None))
        authors = cls_attr.pop("authors", plugin_metadata.get("author_email", "").split(","))
        website = cls_attr.pop("website", "; ".join(plugin_metadata.get("project_url", [])))

        commands = cls_attr.pop("commands", {})
        commands = _build_commands(commands)

        permissions = cls_attr.pop("permissions", {})
        permissions = _build_permissions(permissions, cls_attr.get("default_permission"))

        plugin_description = PluginDescription(
            name=name,
            version=version,
            load=load,
            description=description,
            authors=authors,
            website=website,
            commands=commands,
            permissions=permissions,
            **cls_attr,
        )

        # instantiate plugin
        plugin = cls()
        if not isinstance(plugin, Plugin):
            self.server.logger.error(f"Main class {ep.value} does not extend endstone.plugin.Plugin")
            return None

        plugin._description = plugin_description
        self._plugins.append(plugin)
        return plugin
