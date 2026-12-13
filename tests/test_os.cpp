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

#include <regex>
#include <string>
#include <thread>

#include <gtest/gtest.h>

#include "endstone/core/os.h"

namespace endstone::core {
namespace {

TEST(Os, ArchIsWhatTheJdkCallsTheCpu)
{
    const auto arch = os::arch();
    EXPECT_TRUE(arch == "amd64" || arch == "aarch64") << arch;
}

TEST(Os, VersionIsMajorDotMinorOnWindowsAndTheKernelReleaseElsewhere)
{
#ifdef _WIN32
    EXPECT_TRUE(std::regex_match(os::version(), std::regex(R"(\d+\.\d+)"))) << os::version();
#else
    EXPECT_TRUE(std::regex_match(os::version(), std::regex(R"(\d+\.\d+.*)"))) << os::version();
#endif
}

TEST(Os, NameIsTheJdksOnThisPlatform)
{
#ifdef _WIN32
    EXPECT_TRUE(os::name().starts_with("Windows ")) << os::name();
#else
    EXPECT_EQ(os::name(), "Linux");
#endif
}

TEST(Os, ActiveProcessorCountIsAtLeastOneAndNoMoreThanTheMachineHas)
{
    EXPECT_GE(os::active_processor_count(), 1);
    EXPECT_LE(os::active_processor_count(), static_cast<int>(std::thread::hardware_concurrency()));
}

TEST(Os, WindowsNamesWorkstationsByBuild)
{
    EXPECT_EQ(os::windows_name(10, 0, 19045, true, true), "Windows 10");
    EXPECT_EQ(os::windows_name(10, 0, 21999, true, true), "Windows 10");
    EXPECT_EQ(os::windows_name(10, 0, 22000, true, true), "Windows 11");
    EXPECT_EQ(os::windows_name(10, 0, 26200, true, true), "Windows 11");
}

TEST(Os, WindowsNamesServersByBuild)
{
    EXPECT_EQ(os::windows_name(10, 0, 14393, false, true), "Windows Server 2016");
    EXPECT_EQ(os::windows_name(10, 0, 17762, false, true), "Windows Server 2016");
    EXPECT_EQ(os::windows_name(10, 0, 17763, false, true), "Windows Server 2019");
    EXPECT_EQ(os::windows_name(10, 0, 20348, false, true), "Windows Server 2022");
    EXPECT_EQ(os::windows_name(10, 0, 26040, false, true), "Windows Server 2025");
}

TEST(Os, WindowsNamesTheOlderVersions)
{
    EXPECT_EQ(os::windows_name(6, 1, 7601, true, true), "Windows 7");
    EXPECT_EQ(os::windows_name(6, 3, 9600, true, true), "Windows 8.1");
    EXPECT_EQ(os::windows_name(6, 1, 7601, false, true), "Windows Server 2008 R2");
    EXPECT_EQ(os::windows_name(5, 2, 3790, true, true), "Windows XP");
    EXPECT_EQ(os::windows_name(5, 2, 3790, false, true), "Windows 2003");
    EXPECT_EQ(os::windows_name(11, 0, 30000, true, true), "Windows NT (unknown)");
}

TEST(Os, WindowsNamesNtBeforeFiveAndTheUnknownMinors)
{
    EXPECT_EQ(os::windows_name(3, 51, 1057, true, true), "Windows NT");
    EXPECT_EQ(os::windows_name(4, 0, 1381, true, false), "Windows NT");
    EXPECT_EQ(os::windows_name(2, 0, 0, true, true), "Windows NT");
    EXPECT_EQ(os::windows_name(5, 0, 2195, true, false), "Windows 2000");
    EXPECT_EQ(os::windows_name(5, 1, 2600, true, false), "Windows XP");
    EXPECT_EQ(os::windows_name(5, 2, 3790, true, false), "Windows 2003");
    EXPECT_EQ(os::windows_name(5, 3, 0, true, true), "Windows NT (unknown)");
    EXPECT_EQ(os::windows_name(6, 0, 6002, true, true), "Windows Vista");
    EXPECT_EQ(os::windows_name(6, 2, 9200, true, true), "Windows 8");
    EXPECT_EQ(os::windows_name(6, 4, 0, true, true), "Windows NT (unknown)");
    EXPECT_EQ(os::windows_name(6, 0, 6002, false, true), "Windows Server 2008");
    EXPECT_EQ(os::windows_name(6, 2, 9200, false, true), "Windows Server 2012");
    EXPECT_EQ(os::windows_name(6, 3, 9600, false, true), "Windows Server 2012 R2");
    EXPECT_EQ(os::windows_name(6, 4, 0, false, true), "Windows NT (unknown)");
    EXPECT_EQ(os::windows_name(7, 0, 0, true, true), "Windows NT (unknown)");
    EXPECT_EQ(os::windows_name(10, 1, 19045, true, true), "Windows NT (unknown)");
    EXPECT_EQ(os::windows_name(10, 1, 19045, false, true), "Windows NT (unknown)");
}

TEST(Os, WindowsNamesServerBuildBoundaries)
{
    EXPECT_EQ(os::windows_name(10, 0, 20347, false, true), "Windows Server 2019");
    EXPECT_EQ(os::windows_name(10, 0, 26039, false, true), "Windows Server 2022");
    EXPECT_EQ(os::windows_name(10, 0, 22000, false, true), "Windows Server 2022");
}

TEST(Os, CgroupQuotaRoundsUpToWholeProcessors)
{
    EXPECT_EQ(os::cgroup_processor_count(8, 150000, 100000), 2);
    EXPECT_EQ(os::cgroup_processor_count(8, 100000, 100000), 1);
    EXPECT_EQ(os::cgroup_processor_count(8, 50000, 100000), 1);
}

TEST(Os, CgroupQuotaRoundsTheFloatQuotientUp)
{
    EXPECT_EQ(os::cgroup_processor_count(8, 100001, 100000), 2);
    EXPECT_EQ(os::cgroup_processor_count(8, 320000, 100000), 4);
    EXPECT_EQ(os::cgroup_processor_count(8, 1, 100000), 1);
    EXPECT_EQ(os::cgroup_processor_count(8, 201000, 100000), 3);
    EXPECT_EQ(os::cgroup_processor_count(28, 150000, 100000), 2);
}

TEST(Os, CgroupQuotaOfZeroLeavesTheHostCount)
{
    EXPECT_EQ(os::cgroup_processor_count(8, 0, 100000), 8);
}

TEST(Os, CgroupQuotaNeverExceedsTheHost)
{
    EXPECT_EQ(os::cgroup_processor_count(4, 800000, 100000), 4);
}

TEST(Os, NoCgroupQuotaLeavesTheHostCount)
{
    EXPECT_EQ(os::cgroup_processor_count(8, -1, 100000), 8);
    EXPECT_EQ(os::cgroup_processor_count(8, -2, 100000), 8);
    EXPECT_EQ(os::cgroup_processor_count(8, 200000, 0), 8);
    EXPECT_EQ(os::cgroup_processor_count(8, 200000, -2), 8);
}

}  // namespace
}  // namespace endstone::core
