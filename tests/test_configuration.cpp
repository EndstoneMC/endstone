// Copyright (c) 2026, The Endstone Project. (https://endstone.dev) All Rights Reserved.
// Licensed under the Apache License, Version 2.0.
#include <fstream>

#include <gtest/gtest.h>

#include "endstone/configuration.h"

namespace {
void setEnv(const char *name, const char *value)
{
#ifdef _WIN32
    _putenv_s(name, value);
#else
    setenv(name, value, 1);
#endif
}

void unsetEnv(const char *name)
{
#ifdef _WIN32
    _putenv_s(name, "");
#else
    unsetenv(name);
#endif
}

class ConfigurationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        path = std::filesystem::temp_directory_path() / "endstone_configuration_test.toml";
        std::ofstream(path) << "[database]\nport = 5432\nhost = 'local'\nmax-connections = 8\n"
                               "servers = ['first', 'second']\n";
    }
    void TearDown() override
    {
        unsetEnv("ENDSTONE_CONFIG_TEST__DATABASE__PORT");
        unsetEnv("ENDSTONE_CONFIG_TEST__DATABASE__SERVERS__0");
        unsetEnv("ENDSTONE_CONFIG_TEST__NEW__VALUE");
        unsetEnv("ENDSTONE_CONFIG_TEST__DATABASE__ENABLED");
        std::filesystem::remove(path);
    }
    std::filesystem::path path;
};

TEST_F(ConfigurationTest, OverlaysWithoutWritingFile)
{
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__PORT", "1234");
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__SERVERS__0", "override");
    setEnv("ENDSTONE_CONFIG_TEST__NEW__VALUE", "secret");
    endstone::Configuration config(path, "ENDSTONE_CONFIG_TEST");
    EXPECT_EQ(config.getInt("DATABASE:port"), 1234);
    EXPECT_EQ(config.get("database:host"), "local");
    EXPECT_EQ(config.getInt("database:max_connections"), 8);
    EXPECT_EQ(config.get("database:servers:0"), "override");
    EXPECT_EQ(config.get("database:servers:1"), "second");
    EXPECT_EQ(config.get("new:value"), "secret");
    EXPECT_EQ(config.getChildren("database:servers"), (std::vector<std::string>{"0", "1"}));
    EXPECT_EQ(endstone::Configuration(path).getInt("database:port"), 5432);
}

TEST_F(ConfigurationTest, InvalidAndMissingValues)
{
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__PORT", "secret");
    endstone::Configuration config(path, "ENDSTONE_CONFIG_TEST");
    EXPECT_THROW((void)config.getInt("database:port"), std::invalid_argument);
    EXPECT_FALSE(config.get("missing"));
    EXPECT_FALSE(config.getBool("missing"));
}

TEST_F(ConfigurationTest, SnapshotsAndEnvironmentOnly)
{
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__ENABLED", "true");
    const endstone::Configuration first(path, "ENDSTONE_CONFIG_TEST");
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__ENABLED", "false");
    const endstone::Configuration second(path, "ENDSTONE_CONFIG_TEST");
    EXPECT_EQ(first.getBool("database:enabled"), true);
    EXPECT_EQ(second.getBool("database:enabled"), false);
    const endstone::Configuration no_file(path.string() + ".missing", "ENDSTONE_CONFIG_TEST");
    EXPECT_EQ(no_file.getBool("database:enabled"), false);
}

TEST_F(ConfigurationTest, RejectsCollidingKeys)
{
    std::ofstream(path) << "some-key = 1\nsome_key = 2\n";
    EXPECT_THROW((endstone::Configuration{path}), std::invalid_argument);
}

class CustomProvider : public endstone::ConfigurationProvider {
public:
    [[nodiscard]] endstone::ConfigurationValues load() const override
    {
        return {{"Database:HOST", "custom"}, {"extra:value", "42"}};
    }
};

TEST_F(ConfigurationTest, ProviderOrderAndSnapshots)
{
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__PORT", "1234");
    endstone::ConfigurationBuilder builder;
    builder.addDefaults({{"database:port", "1"}, {"default:value", "yes"}})
        .addToml(path)
        .addEnvironment("ENDSTONE_CONFIG_TEST")
        .addProvider(std::make_shared<CustomProvider>());
    const auto first = builder.build();
    EXPECT_EQ(first.getInt("database:port"), 1234);
    EXPECT_EQ(first.get("database:host"), "custom");
    EXPECT_EQ(first.get("default:value"), "yes");
    EXPECT_EQ(first.getInt("extra:value"), 42);
    setEnv("ENDSTONE_CONFIG_TEST__DATABASE__PORT", "5678");
    EXPECT_EQ(first.getInt("database:port"), 1234);
    EXPECT_EQ(builder.build().getInt("database:port"), 5678);
}

TEST_F(ConfigurationTest, RejectsAmbiguousProviderKeys)
{
    endstone::ConfigurationBuilder builder;
    builder.addDefaults({{"some-key", "1"}, {"some_key", "2"}});
    EXPECT_THROW((void)builder.build(), std::invalid_argument);
    EXPECT_THROW(builder.addProvider(nullptr), std::invalid_argument);
}
}  // namespace
