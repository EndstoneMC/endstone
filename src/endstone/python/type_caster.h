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

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>

#include "endstone/endstone.hpp"

namespace pybind11::detail {
template <>
class type_caster<endstone::UUID> {
public:
    // Python -> C++
    bool load(handle src, bool)
    {
        /* Extract PyObject from handle */
        PyObject *source = src.ptr();

        /* Check if the Python Object is a UUID instance */
        PyObject *uuid_module = PyImport_ImportModule("uuid");
        PyObject *uuid_class = PyObject_GetAttrString(uuid_module, "UUID");
        if (!PyObject_IsInstance(source, uuid_class)) {
            Py_XDECREF(uuid_module);
            Py_XDECREF(uuid_class);
            return false;
        }

        /* Now try to convert into C++ object */
        PyObject *bytes = PyObject_GetAttrString(source, "bytes");
        if (PyBytes_GET_SIZE(bytes) != 16) {
            Py_XDECREF(bytes);
            Py_XDECREF(uuid_module);
            Py_XDECREF(uuid_class);
            throw value_error("UUID bytes size must be 16");
        }

        const char *bytes_data = PyBytes_AS_STRING(bytes);
        for (int i = 0; i < 16; i++) {
            value.data[i] = bytes_data[i];
        }

        /* Clean up */
        Py_XDECREF(bytes);
        Py_XDECREF(uuid_module);
        Py_XDECREF(uuid_class);
        return true;
    }

    // C++ -> Python
    static handle cast(endstone::UUID src, return_value_policy /* policy */, handle /* parent */)
    {
        PyObject *uuid_module = PyImport_ImportModule("uuid");
        PyObject *uuid_class = PyObject_GetAttrString(uuid_module, "UUID");

        // Create Python bytes object from the UUID struct data.
        PyObject *py_bytes = PyBytes_FromStringAndSize(reinterpret_cast<const char *>(src.data), 16);

        // Create a dictionary to hold keyword arguments for the UUID constructor.
        PyObject *kwargs = PyDict_New();
        PyDict_SetItemString(kwargs, "bytes", py_bytes);

        PyObject *res = PyObject_Call(uuid_class, PyTuple_New(0), kwargs);

        Py_XDECREF(py_bytes);
        Py_XDECREF(kwargs);
        Py_XDECREF(uuid_module);
        Py_XDECREF(uuid_class);

        return {res};
    }

    PYBIND11_TYPE_CASTER(endstone::UUID, const_name("uuid.UUID"));
};

template <typename Value>
class type_caster<endstone::Result<Value>> {
public:
    using value_conv = make_caster<Value>;

    template <typename T>
    static handle cast(T &&src, return_value_policy policy, handle parent)
    {
        if (!src) {
            throw std::runtime_error(src.error());
        }
        if (!std::is_lvalue_reference<T>::value) {
            policy = return_value_policy_override<Value>::policy(policy);
        }
        return value_conv::cast(*std::forward<T>(src), policy, parent);
    }
    PYBIND11_TYPE_CASTER(endstone::Result<Value>, value_conv::name);
};

template <>
class type_caster<endstone::Result<void>> {
public:
    template <typename T>
    static handle cast(T &&src, return_value_policy policy, handle parent)
    {
        if (!src) {
            throw std::runtime_error(src.error());
        }
        return none().release();
    }
    PYBIND11_TYPE_CASTER(endstone::Result<void>, const_name("None"));
};

// Type caster for endstone::Image <-> numpy.ndarray of uint8 RGBA
template <>
class type_caster<endstone::Image> {
public:
    explicit type_caster() : value(endstone::Image::Type::Invalid, 0, 0) {}

    // Convert from Python -> C++
    bool load(handle src, bool)
    {
        // Ensure the object is a NumPy array of uint8
        auto array = pybind11::array_t<uint8_t, pybind11::array::c_style | pybind11::array::forcecast>::ensure(src);
        if (!array) {
            return false;
        }

        int ndim = array.ndim();
        int height, width, depth;
        endstone::Image::Type img_type;

        if (ndim == 2) {
            // Grayscale image: shape = (height, width)
            height = static_cast<int>(array.shape(0));
            width = static_cast<int>(array.shape(1));
            depth = 1;
            img_type = endstone::Image::Type::Grayscale;
        }
        else if (ndim == 3) {
            // RGB or RGBA image: shape = (height, width, depth)
            height = static_cast<int>(array.shape(0));
            width = static_cast<int>(array.shape(1));
            depth = static_cast<int>(array.shape(2));
            if (depth == 3) {
                img_type = endstone::Image::Type::RGB;
            }
            else if (depth == 4) {
                img_type = endstone::Image::Type::RGBA;
            }
            else {
                throw type_error("expected the last dimension to be 3 (RGB) or 4 (RGBA)");
            }
        }
        else {
            // Unsupported number of dimensions
            throw type_error("expected a 2D (grayscale) or 3D (RGB/RGBA) array");
        }

        // Compute expected buffer size
        size_t expected_size = static_cast<size_t>(height) * width * depth;
        // Pointer to the raw data in the NumPy array
        uint8_t *data_ptr = reinterpret_cast<uint8_t *>(array.mutable_data());

        // Copy into a std::string
        std::string buffer(reinterpret_cast<char *>(data_ptr), expected_size);

        // Construct an Image from the byte buffer
        auto result = endstone::Image::fromBuffer(img_type, width, height, buffer);
        if (!result) {
            throw type_error("failed to construct Image from buffer");
        }
        // Move the constructed Image into the caster's value
        value = std::move(result.value());
        return true;
    }

    // Convert from C++ -> Python
    static handle cast(endstone::Image src, return_value_policy /* policy */, handle /* parent */)
    {
        int width = src.getWidth();
        int height = src.getHeight();
        int depth = src.getDepth();

        // Decide on the NumPy shape
        std::vector<ssize_t> shape;
        if (depth == 1) {
            // Grayscale: 2D array
            shape = {static_cast<ssize_t>(height), static_cast<ssize_t>(width)};
        }
        else {
            // RGB or RGBA: 3D array
            shape = {static_cast<ssize_t>(height), static_cast<ssize_t>(width), static_cast<ssize_t>(depth)};
        }

        // Allocate a new NumPy array of type uint8
        auto array = pybind11::array_t<uint8_t>(shape);
        // Copy the pixel data from the Image into the NumPy buffer
        uint8_t *buffer_ptr = array.mutable_data();
        auto data_view = src.getData();  // std::string_view of the underlying bytes
        std::memcpy(buffer_ptr, data_view.data(), data_view.size());

        return array.release();
    }

    PYBIND11_TYPE_CASTER(endstone::Image, const_name("numpy.ndarray[numpy.uint8]"));
};

template <>
class type_caster<endstone::Color> {
public:
    explicit type_caster() : value(0, 0, 0) {}

    // Python -> C++
    bool load(handle src, bool)
    {
        if (!pybind11::isinstance<sequence>(src)) {
            return false;
        }

        auto seq = reinterpret_borrow<sequence>(src);
        size_t len = seq.size();

        if (len != 3 && len != 4) {
            throw value_error("Color tuple must have length 3 or 4");
        }

        // Cast elements to int
        try {
            auto color =
                endstone::Color::fromRGBA(seq[0].cast<uint8_t>(), seq[1].cast<uint8_t>(), seq[2].cast<uint8_t>(),
                                          static_cast<uint8_t>(len == 4 ? seq[3].cast<uint8_t>() : 255));
            value = std::move(color);
        }
        catch (const cast_error &) {
            throw value_error("Color elements must be integers");
        }
        return true;
    }

    // C++ -> Python
    static handle cast(const endstone::Color &src, return_value_policy /* policy */, handle /* parent */)
    {
        return make_tuple(src.getRed(), src.getGreen(), src.getBlue(), src.getAlpha()).release();
    }

    PYBIND11_TYPE_CASTER(endstone::Color, const_name("tuple[int, ...]"));
};

template <>
class type_caster<endstone::Identifier<void>> : public type_caster_base<endstone::Identifier<void>> {};

template <typename T>
class type_caster<endstone::Identifier<T>> {
    using value_conv = make_caster<T>;
    using identifier_conv = make_caster<endstone::Identifier<void>>;

public:
    explicit type_caster() : value("") {}
    // Python -> C++
    bool load(handle src, bool convert)
    {
        identifier_conv identifier_caster;
        if (identifier_caster.load(src, false)) {
            const auto &identifier = cast_op<const endstone::Identifier<void> &>(identifier_caster);
            value = endstone::Identifier<T>(identifier.getNamespace(), identifier.getKey());
            return true;
        }
        if constexpr (
            requires { sizeof(T); } &&
            requires(const T &entry) {
                { entry.getId() } -> std::convertible_to<endstone::Identifier<T>>;
            }) {
            value_conv entry_caster;
            if (entry_caster.load(src, false)) {
                value = cast_op<const T &>(entry_caster).getId();
                return true;
            }
        }
        make_caster<std::string_view> str_caster;
        if (!str_caster.load(src, convert)) {
            return false;
        }
        try {
            value = static_cast<std::string_view &>(str_caster);
            return true;
        }
        catch (const std::exception &e) {
            throw value_error(e.what());
        }
    }

    // C++ -> Python
    static handle cast(const endstone::Identifier<T> &src, return_value_policy /* policy */, handle parent)
    {
        return identifier_conv::cast(endstone::Identifier<void>(src.getNamespace(), src.getKey()),
                                     return_value_policy::move, parent);
    }

    PYBIND11_TYPE_CASTER(endstone::Identifier<T>,
                         const_name("endstone.Identifier[") + value_conv::name + io_name("] | str", "]"));
};

template <>
class type_caster<endstone::nbt::Tag> {
public:
    bool load(handle src, bool)
    {
        if (!src) {
            return false;
        }
        auto type = type::of(src);
        if (type.is(type::of<endstone::ByteTag>())) {
            value = src.cast<endstone::ByteTag>();
            return true;
        }
        if (type.is(type::of<endstone::ShortTag>())) {
            value = src.cast<endstone::ShortTag>();
            return true;
        }
        if (type.is(type::of<endstone::IntTag>())) {
            value = src.cast<endstone::IntTag>();
            return true;
        }
        if (type.is(type::of<endstone::LongTag>())) {
            value = src.cast<endstone::LongTag>();
            return true;
        }
        if (type.is(type::of<endstone::FloatTag>())) {
            value = src.cast<endstone::FloatTag>();
            return true;
        }
        if (type.is(type::of<endstone::DoubleTag>())) {
            value = src.cast<endstone::DoubleTag>();
            return true;
        }
        if (type.is(type::of<endstone::ByteArrayTag>())) {
            value = src.cast<endstone::ByteArrayTag>();
            return true;
        }
        if (type.is(type::of<endstone::StringTag>())) {
            value = src.cast<endstone::StringTag>();
            return true;
        }
        if (type.is(type::of<endstone::ListTag>())) {
            value = src.cast<endstone::ListTag>();
            return true;
        }
        if (type.is(type::of<endstone::CompoundTag>())) {
            value = src.cast<endstone::CompoundTag>();
            return true;
        }
        if (type.is(type::of<endstone::IntArrayTag>())) {
            value = src.cast<endstone::IntArrayTag>();
            return true;
        }
        return false;
    }

    static handle cast(const endstone::nbt::Tag &src, return_value_policy policy, handle parent)
    {
        return src.visit([&](auto &&args) {
            using T = std::decay_t<decltype(args)>;
            if constexpr (std::is_same_v<T, std::monostate>) {
                return none().release();
            }
            else {
                return pybind11::cast(args, policy, parent).release();
            }
        });
    }

    PYBIND11_TYPE_CASTER(endstone::nbt::Tag, const_name("endstone.nbt.Tag"));
};

template <typename T>
class type_caster<endstone::NotNull<T>> {
    using value_conv = make_caster<std::shared_ptr<T>>;
    std::shared_ptr<T> value_;

public:
    static constexpr auto name = value_conv::name;  // NOLINT(readability-identifier-naming)

    bool load(handle src, bool convert)
    {
        if (!src) {
            return false;
        }
        if (src.is_none()) {
            return false;
        }
        value_conv caster;
        if (!caster.load(src, convert)) {
            return false;
        }
        value_ = cast_op<std::shared_ptr<T>>(std::move(caster));
        return true;
    }

    static handle cast(const endstone::NotNull<T> &src, return_value_policy policy, handle parent)
    {
        return value_conv::cast(src.get(), policy, parent);
    }

    template <typename>
    using cast_op_type = endstone::NotNull<T>;  // NOLINT(readability-identifier-naming)
    // NOLINTNEXTLINE(google-explicit-constructor)
    operator endstone::NotNull<T>() { return endstone::NotNull<T>(value_); }
};

template <typename T>
class type_caster<endstone::Nullable<T>> {
public:
    using value_conv = make_caster<std::shared_ptr<T>>;
    bool load(handle src, bool convert)
    {
        if (!src) {
            return false;
        }
        if (src.is_none()) {
            return true;
        }
        value_conv caster;
        if (!caster.load(src, convert)) {
            return false;
        }
        value = cast_op<std::shared_ptr<T>>(std::move(caster));
        return true;
    }

    static handle cast(const endstone::Nullable<T> &src, return_value_policy policy, handle parent)
    {
        return value_conv::cast(src.get(), policy, parent);
    }
    PYBIND11_TYPE_CASTER(endstone::Nullable<T>, value_conv::name | make_caster<none>::name);
};
}  // namespace pybind11::detail

namespace pybind11::detail {
template <typename Container>
constexpr auto opaque_container_name()
{
    if constexpr (requires { typename Container::mapped_type; }) {
        return const_name("dict[") + make_caster<typename Container::key_type>::name + const_name(", ") +
               make_caster<typename Container::mapped_type>::name + const_name("]");
    }
    else if constexpr (requires { typename Container::key_type; }) {
        return const_name("set[") + make_caster<typename Container::value_type>::name + const_name("]");
    }
    else {
        return const_name("list[") + make_caster<typename Container::value_type>::name + const_name("]");
    }
}
}  // namespace pybind11::detail

#define ENDSTONE_PYTHON_MAKE_OPAQUE(...)                                    \
    PYBIND11_NAMESPACE_BEGIN(PYBIND11_NAMESPACE)                            \
    namespace detail {                                                      \
    template <>                                                             \
    class type_caster<__VA_ARGS__> : public type_caster_base<__VA_ARGS__> { \
    public:                                                                 \
        static constexpr auto name = opaque_container_name<__VA_ARGS__>();  \
    };                                                                      \
    }                                                                       \
    PYBIND11_NAMESPACE_END(PYBIND11_NAMESPACE)

ENDSTONE_PYTHON_MAKE_OPAQUE(std::vector<endstone::NotNull<endstone::Block>>)
ENDSTONE_PYTHON_MAKE_OPAQUE(std::unordered_map<std::string, bool>)
ENDSTONE_PYTHON_MAKE_OPAQUE(std::unordered_set<endstone::NotNull<endstone::Player>>)
ENDSTONE_PYTHON_MAKE_OPAQUE(std::unordered_set<endstone::NotNull<endstone::CommandSender>>)
