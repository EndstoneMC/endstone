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

namespace absl {
template <typename Signature>
class AnyInvocable;
}  // namespace absl

namespace webrtc {

class Location;
class TimeDelta;

class TaskQueueBase {
public:
    virtual void Delete() = 0;
    // ...

protected:
    struct PostTaskTraits {};
    struct PostDelayedTaskTraits {
        bool high_precision;
    };
    virtual void PostTaskImpl(absl::AnyInvocable<void() &&>, const PostTaskTraits &, const Location &) = 0;
    virtual void PostDelayedTaskImpl(absl::AnyInvocable<void() &&>, TimeDelta, const PostDelayedTaskTraits &,
                                     const Location &) = 0;
    virtual ~TaskQueueBase();
};

class Thread : public TaskQueueBase {
public:
    ~Thread() override;
    // ...

protected:
    void PostTaskImpl(absl::AnyInvocable<void() &&>, const PostTaskTraits &, const Location &) override;
    void PostDelayedTaskImpl(absl::AnyInvocable<void() &&>, TimeDelta, const PostDelayedTaskTraits &,
                             const Location &) override;
};

}  // namespace webrtc
