// Copyright (c) 2023, The Endstone Project. (https://endstone.dev) All Rights Reserved.
// Licensed under the Apache License, Version 2.0.
#pragma once

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <iomanip>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <toml++/toml.h>

#ifdef _WIN32
#include <stdlib.h>
#else
extern "C" char **environ;
#endif

namespace endstone {

using ConfigurationValues = std::map<std::string, std::string>;

class ConfigurationBuilder;
class TomlConfigurationProvider;
class EnvironmentConfigurationProvider;

/**
 * An immutable snapshot of values from one or more configuration providers.
 * Paths use ':' as a separator. Environment variables use '__' and a prefix.
 * '-' and '_' in a path segment are equivalent; colliding TOML keys are rejected.
 */
class Configuration {
public:
    explicit Configuration(const std::filesystem::path &file, std::string prefix = "");

    [[nodiscard]] std::optional<std::string> get(std::string_view path) const
    {
        const auto it = values_.find(normalize(path));
        return it == values_.end() ? std::nullopt : std::optional<std::string>(it->second);
    }

    [[nodiscard]] std::optional<bool> getBool(std::string_view path) const
    {
        auto value = get(path);
        if (!value) {
            return std::nullopt;
        }
        std::transform(value->begin(), value->end(), value->begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (*value == "true") {
            return true;
        }
        if (*value == "false") {
            return false;
        }
        throw std::invalid_argument("Invalid boolean configuration value at " + std::string(path));
    }

    [[nodiscard]] std::optional<std::int64_t> getInt(std::string_view path) const
    {
        auto value = get(path);
        if (!value) {
            return std::nullopt;
        }
        std::int64_t result{};
        const auto [end, error] = std::from_chars(value->data(), value->data() + value->size(), result);
        if (error != std::errc{} || end != value->data() + value->size()) {
            throw std::invalid_argument("Invalid integer configuration value at " + std::string(path));
        }
        return result;
    }

    [[nodiscard]] std::optional<double> getDouble(std::string_view path) const
    {
        auto value = get(path);
        if (!value) {
            return std::nullopt;
        }
        std::size_t end = 0;
        try {
            const auto result = std::stod(*value, &end);
            if (end == value->size()) {
                return result;
            }
        }
        catch (const std::exception &) {
        }
        throw std::invalid_argument("Invalid floating-point configuration value at " + std::string(path));
    }

    [[nodiscard]] std::vector<std::string> getChildren(std::string_view path) const
    {
        auto prefix = normalize(path);
        if (!prefix.empty()) {
            prefix += ':';
        }
        std::set<std::string> children;
        for (const auto &[key, value] : values_) {
            if (key.starts_with(prefix)) {
                auto rest = key.substr(prefix.size());
                children.insert(rest.substr(0, rest.find(':')));
            }
        }
        return {children.begin(), children.end()};
    }

private:
    friend class ConfigurationBuilder;
    friend class TomlConfigurationProvider;
    friend class EnvironmentConfigurationProvider;
    Configuration() = default;

    static std::string normalize(std::string_view path)
    {
        std::string result;
        for (unsigned char c : path) {
            result += c == '-' ? '_' : static_cast<char>(std::tolower(c));
        }
        return result;
    }

    void flatten(const toml::node &node, const std::string &path)
    {
        if (const auto *table = node.as_table()) {
            std::set<std::string> keys;
            for (const auto &[key, value] : *table) {
                const auto segment = normalize(key.str());
                if (!keys.insert(segment).second || segment.empty() || segment.find(':') != std::string::npos ||
                    segment.find("__") != std::string::npos) {
                    throw std::invalid_argument("Ambiguous TOML configuration key at " + path);
                }
                flatten(value, path.empty() ? segment : path + ':' + segment);
            }
        }
        else if (const auto *array = node.as_array()) {
            for (std::size_t i = 0; i < array->size(); ++i) {
                flatten(*array->get(i), path + ':' + std::to_string(i));
            }
        }
        else if (node.is_string()) {
            values_[path] = *node.value<std::string>();
        }
        else if (node.is_boolean()) {
            values_[path] = *node.value<bool>() ? "true" : "false";
        }
        else if (node.is_integer()) {
            values_[path] = std::to_string(*node.value<std::int64_t>());
        }
        else if (node.is_floating_point()) {
            std::ostringstream stream;
            stream << std::setprecision(std::numeric_limits<double>::max_digits10) << *node.value<double>();
            values_[path] = stream.str();
        }
        else if (node.is_date() || node.is_time() || node.is_date_time()) {
            std::ostringstream stream;
            node.visit([&stream](const auto &value) { stream << value; });
            values_[path] = stream.str();
        }
        else {
            throw std::invalid_argument("Unsupported TOML configuration value at " + path);
        }
    }

    void loadEnvironment(const std::string &prefix)
    {
        const auto expected = normalize(prefix) + "__";
        std::set<std::string> seen;
#ifdef _WIN32
        char **environment = _environ;
#else
        char **environment = ::environ;
#endif
        for (auto entry = environment; entry && *entry; ++entry) {
            const std::string_view item(*entry);
            const auto equals = item.find('=');
            if (equals == std::string_view::npos) {
                continue;
            }
            auto name = normalize(item.substr(0, equals));
            if (!name.starts_with(expected)) {
                continue;
            }
            name.erase(0, expected.size());
            std::string path;
            for (std::size_t i = 0; i < name.size(); ++i) {
                if (name[i] == '_' && i + 1 < name.size() && name[i + 1] == '_') {
                    path += ':';
                    ++i;
                }
                else {
                    path += name[i];
                }
            }
            if (path.empty() || path.front() == ':' || path.back() == ':' || path.find("::") != std::string::npos ||
                !seen.insert(path).second) {
                throw std::invalid_argument("Invalid environment configuration key");
            }
            values_[path] = std::string(item.substr(equals + 1));
        }
    }

    ConfigurationValues values_;
};

/** Provides hierarchical configuration values. Loading must not modify the source. */
class ConfigurationProvider {
public:
    virtual ~ConfigurationProvider() = default;
    [[nodiscard]] virtual ConfigurationValues load() const = 0;
};

class DefaultsConfigurationProvider : public ConfigurationProvider {
public:
    explicit DefaultsConfigurationProvider(ConfigurationValues values) : values_(std::move(values)) {}
    [[nodiscard]] ConfigurationValues load() const override { return values_; }

private:
    ConfigurationValues values_;
};

class TomlConfigurationProvider : public ConfigurationProvider {
public:
    explicit TomlConfigurationProvider(std::filesystem::path file) : file_(std::move(file)) {}
    [[nodiscard]] ConfigurationValues load() const override
    {
        Configuration result;
        if (std::filesystem::exists(file_)) {
            const auto table = toml::parse_file(file_.string());
            result.flatten(table, "");
        }
        return std::move(result.values_);
    }

private:
    std::filesystem::path file_;
};

class EnvironmentConfigurationProvider : public ConfigurationProvider {
public:
    explicit EnvironmentConfigurationProvider(std::string prefix) : prefix_(std::move(prefix)) {}
    [[nodiscard]] ConfigurationValues load() const override
    {
        Configuration result;
        if (!prefix_.empty()) {
            result.loadEnvironment(prefix_);
        }
        return std::move(result.values_);
    }

private:
    std::string prefix_;
};

/** Builds a snapshot in registration order. Later providers override earlier ones. */
class ConfigurationBuilder {
public:
    ConfigurationBuilder &addProvider(std::shared_ptr<ConfigurationProvider> provider)
    {
        if (!provider) {
            throw std::invalid_argument("Configuration provider must not be null");
        }
        providers_.push_back(std::move(provider));
        return *this;
    }
    ConfigurationBuilder &addDefaults(ConfigurationValues values)
    {
        return addProvider(std::make_shared<DefaultsConfigurationProvider>(std::move(values)));
    }
    ConfigurationBuilder &addToml(std::filesystem::path file)
    {
        return addProvider(std::make_shared<TomlConfigurationProvider>(std::move(file)));
    }
    ConfigurationBuilder &addEnvironment(std::string prefix)
    {
        return addProvider(std::make_shared<EnvironmentConfigurationProvider>(std::move(prefix)));
    }
    [[nodiscard]] Configuration build() const
    {
        Configuration result;
        for (const auto &provider : providers_) {
            std::set<std::string> seen;
            for (auto &[key, value] : provider->load()) {
                auto path = Configuration::normalize(key);
                if (path.empty() || path.front() == ':' || path.back() == ':' || path.find("::") != std::string::npos ||
                    path.find("__") != std::string::npos || !seen.insert(path).second) {
                    throw std::invalid_argument("Invalid or ambiguous configuration provider key");
                }
                result.values_.insert_or_assign(std::move(path), std::move(value));
            }
        }
        return result;
    }

private:
    std::vector<std::shared_ptr<ConfigurationProvider>> providers_;
};

inline Configuration::Configuration(const std::filesystem::path &file, std::string prefix)
    : Configuration(ConfigurationBuilder().addToml(file).addEnvironment(std::move(prefix)).build())
{
}
}  // namespace endstone
