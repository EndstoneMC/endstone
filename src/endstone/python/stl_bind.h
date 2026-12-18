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

#include <cstddef>
#include <iterator>
#include <string>
#include <utility>

#include <pybind11/stl_bind.h>

namespace endstone::python {

template <typename Vector>
class ListIterator {
public:
    explicit ListIterator(Vector &vector) : vector_(vector) {}

    typename Vector::reference operator*() const { return vector_[index_]; }

    ListIterator &operator++()
    {
        ++index_;
        return *this;
    }

    bool operator==(std::default_sentinel_t) const { return index_ >= vector_.size(); }

private:
    Vector &vector_;
    std::size_t index_ = 0;
};

template <typename Vector, typename holder_type = pybind11::default_holder_type<Vector>, typename... Args>
pybind11::class_<Vector, holder_type> bind_vector(pybind11::handle scope, std::string const &name, Args &&...args)
{
    auto cl = pybind11::bind_vector<Vector, holder_type>(scope, name, std::forward<Args>(args)...);
    cl.attr("__iter__") = pybind11::cpp_function(
        [](Vector &vector) {
            return pybind11::make_iterator<pybind11::return_value_policy::reference_internal, ListIterator<Vector>,
                                           std::default_sentinel_t, typename Vector::reference>(
                ListIterator<Vector>(vector), std::default_sentinel);
        },
        pybind11::name("__iter__"), pybind11::is_method(cl), pybind11::keep_alive<0, 1>());
    return cl;
}

}  // namespace endstone::python
