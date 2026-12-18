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

#include <compare>
#include <concepts>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <unordered_set>

#include <gtest/gtest.h>

#include "endstone/util/pointers.h"

using endstone::NotNull;
using endstone::Nullable;
using endstone::Object;
using endstone::WeakReference;

namespace {
struct Base {
    virtual ~Base() = default;
};

struct Derived : Base {};

struct Tagged {
    virtual ~Tagged() = default;
    int tag = 7;
};

struct Shape : Object {
    [[nodiscard]] endstone::ClassInfo getClassInfo() const override { return typeid(Shape); }
    [[nodiscard]] bool isInstanceOf(endstone::ClassInfo target) const override { return target == typeid(Shape); }
};

struct Circle : Tagged, Shape {
    [[nodiscard]] endstone::ClassInfo getClassInfo() const override { return typeid(Circle); }
    [[nodiscard]] bool isInstanceOf(endstone::ClassInfo target) const override
    {
        return target == typeid(Circle) || Shape::isInstanceOf(target);
    }
};

struct Square : Shape {
    [[nodiscard]] endstone::ClassInfo getClassInfo() const override { return typeid(Square); }
    [[nodiscard]] bool isInstanceOf(endstone::ClassInfo target) const override
    {
        return target == typeid(Square) || Shape::isInstanceOf(target);
    }
};

template <class Handle, class U>
concept CanNarrow = requires(const Handle &h) {
    { h.template is<U>() } -> std::same_as<bool>;
    h.template as<U>();
};
}  // namespace

TEST(NotNullTest, ReferenceToOwnedObjectSharesOwnership)
{
    auto circle = std::make_shared<Circle>();
    Circle &ref = *circle;
    const NotNull<Shape> shape = ref;
    EXPECT_EQ(shape.get().get(), static_cast<Shape *>(circle.get()));
    EXPECT_EQ(circle.use_count(), 2);
    const NotNull<Circle> same(ref);
    EXPECT_EQ(same.get(), circle);
    EXPECT_EQ(same->tag, 7);
    EXPECT_EQ(circle.use_count(), 3);
}

TEST(NotNullTest, ReferenceToObjectOwnedWithCustomDeleter)
{
    bool deleted = false;
    {
        std::shared_ptr<Shape> owner(new Square, [&deleted](const Shape *p) {
            deleted = true;
            delete p;
        });
        const NotNull<Square> square(static_cast<Square &>(*owner));
        EXPECT_EQ(square.get().get(), owner.get());
        EXPECT_EQ(owner.use_count(), 2);
    }
    EXPECT_TRUE(deleted);
}

TEST(NotNullTest, ConstReferenceGivesConstHandle)
{
    auto square = std::make_shared<Square>();
    const Square &ref = *square;
    const NotNull<const Shape> shape = ref;
    EXPECT_EQ(shape.get().get(), square.get());
    EXPECT_EQ(square.use_count(), 2);
    static_assert(!std::is_constructible_v<NotNull<Shape>, const Square &>);
}

TEST(NotNullTest, ReferenceToUnownedObjectThrowsBadWeakPtr)
{
    Square square;
    EXPECT_THROW(NotNull<Shape>{square}, std::bad_weak_ptr);
    auto *raw = new Circle;
    EXPECT_THROW(NotNull<Circle>{*raw}, std::bad_weak_ptr);
    delete raw;
}

TEST(NotNullTest, ReferenceConversionRequiresObjectOfConvertibleType)
{
    static_assert(std::is_convertible_v<Square &, NotNull<Shape>>);
    static_assert(!std::is_constructible_v<NotNull<Square>, Shape &>);
    static_assert(!std::is_constructible_v<NotNull<Circle>, Square &>);
    static_assert(!std::is_constructible_v<NotNull<Tagged>, Tagged &>);
    static_assert(!std::is_constructible_v<NotNull<Shape>, Square &&>);
}

TEST(NotNullTest, SharedPtrConstructionAcceptsNull)
{
    EXPECT_NO_THROW(NotNull<Shape>{std::shared_ptr<Shape>{}});
}

TEST(NotNullTest, ConvertsFromDerivedSharedPtrAndNotNull)
{
    auto derived = std::make_shared<Derived>();
    NotNull<Base> from_shared = derived;
    NotNull<Derived> derived_handle(derived);
    NotNull<Base> from_notnull = derived_handle;
    EXPECT_EQ(from_shared.get(), derived);
    EXPECT_EQ(from_notnull.get(), derived);
}

TEST(NotNullTest, CovariantConstructionAcceptsNull)
{
    EXPECT_NO_THROW(NotNull<Base>{std::shared_ptr<Derived>{}});
}

TEST(NotNullTest, ConstructionFromNullableSharesItsValueAndAcceptsNull)
{
    auto ptr = std::make_shared<Base>();
    const Nullable<Base> filled(ptr);
    const NotNull<Base> handle(filled);
    EXPECT_EQ(handle.get(), ptr);

    const Nullable<Base> empty;
    EXPECT_NO_THROW(NotNull<Base>{empty});
}

TEST(NotNullTest, ConstructionFromNullableIsExplicit)
{
    static_assert(!std::is_convertible_v<Nullable<Base>, NotNull<Base>>);
    static_assert(std::is_constructible_v<NotNull<Base>, const Nullable<Base> &>);
}

TEST(NotNullTest, CastReturnsDerivedHandleToSameObject)
{
    auto derived = std::make_shared<Derived>();
    const NotNull<Base> base(derived);
    EXPECT_EQ(base.cast<Derived>().get(), derived);
}

TEST(NotNullTest, HandlesToSameObjectCompareAndHashEqual)
{
    auto a = std::make_shared<Base>();
    auto b = std::make_shared<Base>();
    NotNull<Base> ha(a);
    NotNull<Base> ha2(a);
    NotNull<Base> hb(b);
    EXPECT_EQ(ha, ha2);
    EXPECT_NE(ha, hb);

    std::unordered_set<NotNull<Base>> set;
    set.insert(ha);
    set.insert(ha2);
    set.insert(hb);
    EXPECT_EQ(set.size(), 2);
}

TEST(NullableTest, ReferenceToOwnedObjectSharesOwnership)
{
    auto circle = std::make_shared<Circle>();
    const Nullable<Shape> shape(*circle);
    EXPECT_EQ(shape.get().get(), static_cast<Shape *>(circle.get()));
    EXPECT_EQ(circle.use_count(), 2);
}

TEST(NullableTest, ReferenceToUnownedObjectThrowsBadWeakPtr)
{
    Square square;
    EXPECT_THROW(Nullable<Shape>{square}, std::bad_weak_ptr);
    static_assert(std::is_convertible_v<Square &, Nullable<Shape>>);
    static_assert(!std::is_constructible_v<Nullable<Shape>, const Square &>);
}

TEST(NullableTest, ConstReferenceGivesConstHandle)
{
    auto square = std::make_shared<Square>();
    const Square &ref = *square;
    const Nullable<const Shape> shape(ref);
    EXPECT_EQ(shape.get().get(), square.get());
    EXPECT_EQ(square.use_count(), 2);
}

TEST(NullableTest, ValueThrowsWhenEmptyAndReturnsTheHeldPointerOtherwise)
{
    Nullable<Base> empty;
    EXPECT_FALSE(static_cast<bool>(empty));
    EXPECT_TRUE(empty == nullptr);
    EXPECT_THROW(empty.value(), std::runtime_error);

    auto ptr = std::make_shared<Base>();
    Nullable<Base> filled(ptr);
    EXPECT_TRUE(static_cast<bool>(filled));
    EXPECT_EQ(filled.value().get(), ptr);
}

TEST(NullableTest, ValueReturnsNotNullSharingOwnership)
{
    auto ptr = std::make_shared<Base>();
    const Nullable<Base> filled(ptr);
    static_assert(std::is_same_v<decltype(filled.value()), NotNull<Base>>);
    const NotNull<Base> handle = filled.value();
    EXPECT_EQ(handle.get(), ptr);
    EXPECT_EQ(ptr.use_count(), 3);
}

TEST(NotNullTest, EqualsNullptrOnlyWhenEmpty)
{
    const NotNull<Base> empty(std::shared_ptr<Base>{});
    const NotNull<Base> filled(std::make_shared<Base>());
    EXPECT_TRUE(empty == nullptr);
    EXPECT_TRUE(nullptr == empty);
    EXPECT_FALSE(empty != nullptr);
    EXPECT_TRUE(filled != nullptr);
    EXPECT_TRUE(nullptr != filled);
}

TEST(NullableTest, EqualsNullptrOnlyWhenEmpty)
{
    const Nullable<Base> empty;
    const Nullable<Base> filled(std::make_shared<Base>());
    EXPECT_TRUE(empty == nullptr);
    EXPECT_TRUE(nullptr == empty);
    EXPECT_FALSE(empty != nullptr);
    EXPECT_TRUE(filled != nullptr);
    EXPECT_TRUE(nullptr != filled);
}

TEST(NullableTest, ConvertsFromDerivedNotNullSharedPtrAndNullable)
{
    auto derived = std::make_shared<Derived>();
    NotNull<Derived> not_null(derived);
    const Nullable<Derived> nullable(derived);
    Nullable<Base> from_not_null = not_null;
    Nullable<Base> from_shared = derived;
    Nullable<Base> from_nullable = nullable;
    EXPECT_EQ(from_not_null.get(), derived);
    EXPECT_EQ(from_shared.get(), derived);
    EXPECT_EQ(from_nullable.get(), derived);
}

TEST(NullableTest, CastReturnsDerivedHandleToSameObjectOrNull)
{
    auto derived = std::make_shared<Derived>();
    const Nullable<Base> base(derived);
    EXPECT_EQ(base.cast<Derived>().get(), derived);

    const Nullable<Base> empty;
    EXPECT_FALSE(static_cast<bool>(empty.cast<Derived>()));
}

TEST(NullableTest, HandlesToSameObjectHashEqualAndNullIsDistinct)
{
    auto a = std::make_shared<Base>();
    std::unordered_set<Nullable<Base>> set;
    set.insert(Nullable<Base>(a));
    set.insert(Nullable<Base>(a));
    set.insert(Nullable<Base>{});
    EXPECT_EQ(set.size(), 2);
}

TEST(PointersTest, ReferencePassedWhereHandleIsExpected)
{
    const auto take_not_null = [](const NotNull<Shape> &shape) {
        return shape.get().use_count();
    };
    const auto take_nullable = [](const Nullable<Shape> &shape) {
        return shape.get().use_count();
    };

    auto circle = std::make_shared<Circle>();
    EXPECT_EQ(take_not_null(*circle), 2);
    EXPECT_EQ(take_nullable(*circle), 2);

    Square square;
    EXPECT_THROW(take_not_null(square), std::bad_weak_ptr);
    EXPECT_THROW(take_nullable(square), std::bad_weak_ptr);
}

TEST(PointersTest, ConstReferencePassedWhereConstHandleIsExpected)
{
    const auto take_not_null = [](const NotNull<const Shape> &shape) {
        return shape.get();
    };
    const auto take_nullable = [](const Nullable<const Shape> &shape) {
        return shape.get();
    };

    auto square = std::make_shared<Square>();
    const Square &ref = *square;
    EXPECT_EQ(take_not_null(ref).get(), square.get());
    EXPECT_EQ(take_nullable(ref).get(), square.get());
    static_assert(!std::is_convertible_v<const Square &, NotNull<Shape>>);
    static_assert(!std::is_convertible_v<const Square &, Nullable<Shape>>);
}

TEST(PointersTest, SharedPtrAndReferenceOverloadsStayUnambiguous)
{
    struct Receiver {
        static int pick(const NotNull<Shape> &) { return 0; }
        static int pick(int) { return 1; }
    };
    std::shared_ptr<Shape> square = std::make_shared<Square>();
    EXPECT_EQ(Receiver::pick(square), 0);
    EXPECT_EQ(Receiver::pick(*square), 0);
}

TEST(PointersTest, NotNullAndNullableAreEqualOnlyWhenHoldingTheSameObject)
{
    auto a = std::make_shared<Base>();
    auto b = std::make_shared<Base>();
    const NotNull<Base> not_null(a);
    const Nullable<Base> same(a);
    const Nullable<Base> other(b);
    const Nullable<Base> empty;

    EXPECT_TRUE(not_null == same);
    EXPECT_TRUE(same == not_null);
    EXPECT_FALSE(not_null == other);
    EXPECT_FALSE(other == not_null);
    EXPECT_FALSE(not_null == empty);
    EXPECT_FALSE(empty == not_null);
}

TEST(PointersTest, DerivedNotNullEqualsBaseNullableHoldingTheSameObject)
{
    auto derived = std::make_shared<Derived>();
    const NotNull<Derived> not_null(derived);
    const Nullable<Base> as_base(derived);
    const Nullable<Base> other(std::make_shared<Base>());

    EXPECT_TRUE(not_null == as_base);
    EXPECT_TRUE(as_base == not_null);
    EXPECT_FALSE(not_null == other);
}

TEST(PointersTest, HandlesOfRelatedTypesAreEqualWhenHoldingTheSameObject)
{
    auto circle = std::make_shared<Circle>();
    const NotNull<Circle> not_null_circle(circle);
    const NotNull<Shape> not_null_shape(circle);
    const NotNull<Shape> square(std::make_shared<Square>());
    const Nullable<Circle> nullable_circle(circle);
    const Nullable<Shape> nullable_shape(circle);

    EXPECT_TRUE(not_null_circle == not_null_shape);
    EXPECT_TRUE(not_null_shape == not_null_circle);
    EXPECT_TRUE(not_null_circle != square);
    EXPECT_TRUE(square != not_null_circle);
    EXPECT_TRUE(nullable_circle == nullable_shape);
    EXPECT_TRUE(nullable_shape == nullable_circle);
    EXPECT_TRUE(nullable_circle != Nullable<Shape>{});
}

TEST(PointersTest, HandlesCompareWithSharedPtrByHeldPointer)
{
    auto circle = std::make_shared<Circle>();
    const std::shared_ptr<Shape> other = std::make_shared<Square>();
    const NotNull<Shape> not_null(circle);
    const Nullable<Shape> nullable(circle);
    const Nullable<Shape> empty;

    EXPECT_TRUE(not_null == circle);
    EXPECT_TRUE(circle == not_null);
    EXPECT_TRUE(not_null != other);
    EXPECT_TRUE(other != not_null);
    EXPECT_TRUE(nullable == circle);
    EXPECT_TRUE(circle == nullable);
    EXPECT_TRUE(nullable != other);
    EXPECT_TRUE(other != nullable);
    EXPECT_TRUE(empty == std::shared_ptr<Shape>{});
    EXPECT_FALSE(empty == other);
}

TEST(PointersTest, OrderingFollowsSharedPtr)
{
    auto a = std::make_shared<Base>();
    auto b = std::make_shared<Base>();
    const NotNull<Base> not_null_a(a);
    const NotNull<Base> not_null_b(b);
    const Nullable<Base> nullable_a(a);
    const Nullable<Base> nullable_b(b);

    EXPECT_EQ(not_null_a <=> not_null_b, a <=> b);
    EXPECT_EQ(nullable_a <=> nullable_b, a <=> b);
    EXPECT_EQ(not_null_a <=> nullable_b, a <=> b);
    EXPECT_EQ(nullable_a <=> not_null_b, a <=> b);
    EXPECT_EQ(not_null_a <=> b, a <=> b);
    EXPECT_EQ(a <=> not_null_b, a <=> b);
    EXPECT_EQ(nullable_a <=> b, a <=> b);
    EXPECT_EQ(a <=> nullable_b, a <=> b);
    EXPECT_EQ(not_null_a < not_null_b, a < b);
    EXPECT_EQ(nullable_b > not_null_a, b > a);
    EXPECT_TRUE(not_null_a <= nullable_a);
    EXPECT_TRUE(nullable_a >= not_null_a);
}

TEST(WeakReferenceTest, ReferenceToOwnedObjectDoesNotShareOwnership)
{
    auto circle = std::make_shared<Circle>();
    const WeakReference<Shape> shape = *circle;
    EXPECT_EQ(circle.use_count(), 1);
    EXPECT_EQ(shape.get().get(), circle);
    const WeakReference<Circle> same = *circle;
    EXPECT_EQ(same.get()->tag, 7);
}

TEST(WeakReferenceTest, ReferenceToObjectOwnedWithCustomDeleter)
{
    bool deleted = false;
    {
        std::shared_ptr<Shape> owner(new Square, [&deleted](const Shape *p) {
            deleted = true;
            delete p;
        });
        const WeakReference<Square> square(static_cast<Square &>(*owner));
        EXPECT_EQ(square.get().get(), owner);
        EXPECT_EQ(owner.use_count(), 1);
    }
    EXPECT_TRUE(deleted);
}

TEST(WeakReferenceTest, ReferenceToUnownedObjectThrowsBadWeakPtr)
{
    Square square;
    EXPECT_THROW(WeakReference<Shape>{square}, std::bad_weak_ptr);
}

TEST(WeakReferenceTest, ConstructionFromNotNullAndDerivedNotNull)
{
    auto square = std::make_shared<Square>();
    const NotNull<Square> handle(square);
    const WeakReference<Square> same = handle;
    EXPECT_EQ(same.get().get(), square);
    const WeakReference<Shape> base = handle;
    EXPECT_EQ(base.get().get(), square);
    EXPECT_EQ(square.use_count(), 2);
}

TEST(WeakReferenceTest, ConstructionFromNullableIsExplicitAndRejectsEmpty)
{
    static_assert(!std::is_convertible_v<Nullable<Base>, WeakReference<Base>>);
    static_assert(std::is_constructible_v<WeakReference<Base>, const Nullable<Base> &>);

    auto ptr = std::make_shared<Base>();
    const WeakReference<Base> filled{Nullable<Base>(ptr)};
    EXPECT_EQ(filled.get().get(), ptr);
    EXPECT_THROW(WeakReference<Base>{Nullable<Base>{}}, std::invalid_argument);
}

TEST(WeakReferenceTest, CopyKeepsItsTarget)
{
    auto square = std::make_shared<Square>();
    const WeakReference<Square> first = *square;
    const WeakReference<Square> second = first;
    EXPECT_EQ(first.get().get(), second.get().get());
    EXPECT_EQ(square.use_count(), 1);
}

TEST(WeakReferenceTest, GetReturnsTheObjectWhileAnOwnerLives)
{
    auto square = std::make_shared<Square>();
    const WeakReference<Square> ref = *square;
    EXPECT_FALSE(ref.expired());
    EXPECT_TRUE(static_cast<bool>(ref.get()));
    EXPECT_EQ(ref.get().get(), square);
}

TEST(WeakReferenceTest, GetIsEmptyAndExpiredAfterTheLastOwnerDrops)
{
    auto square = std::make_shared<Square>();
    const WeakReference<Square> ref = *square;
    {
        const auto held = ref.get();
        square.reset();
        EXPECT_FALSE(ref.expired());
        EXPECT_TRUE(static_cast<bool>(held));
    }
    EXPECT_TRUE(ref.expired());
    EXPECT_FALSE(static_cast<bool>(ref.get()));
}

TEST(WeakReferenceTest, HoldingOneDoesNotChangeUseCount)
{
    auto square = std::make_shared<Square>();
    {
        const WeakReference<Square> a = *square;
        const WeakReference<Shape> b = *square;
        const WeakReference<Square> c = a;
        EXPECT_EQ(square.use_count(), 1);
    }
    EXPECT_EQ(square.use_count(), 1);
}

TEST(WeakReferenceTest, ConstReferenceGivesConstReference)
{
    auto square = std::make_shared<Square>();
    const Square &ref = *square;
    const WeakReference<const Shape> shape = ref;
    EXPECT_EQ(shape.get().get(), square);
    static_assert(!std::is_constructible_v<WeakReference<Shape>, const Square &>);
}

TEST(NullableTest, EmptyHandleThrowsOnDereference)
{
    const Nullable<Shape> empty;
    EXPECT_THROW(static_cast<void>(empty.operator->()), std::runtime_error);
    EXPECT_THROW(static_cast<void>(*empty), std::runtime_error);
}

TEST(NotNullTest, MovedFromHandleThrowsOnDereference)
{
    NotNull<Shape> shape = std::make_shared<Square>();
    const NotNull<Shape> taken = std::move(shape);
    EXPECT_THROW(static_cast<void>(shape.operator->()), std::runtime_error);
    EXPECT_NO_THROW(static_cast<void>(taken.operator->()));
}

TEST(NotNullTest, ComparesWithRawPointer)
{
    const auto square = std::make_shared<Square>();
    const NotNull<Shape> shape = square;
    const Square other;
    EXPECT_TRUE(shape == square.get());
    EXPECT_TRUE(shape != &other);
}

TEST(NullableTest, ComparesWithRawPointer)
{
    const auto square = std::make_shared<Square>();
    const Nullable<Shape> shape = square;
    const Nullable<Shape> empty;
    EXPECT_TRUE(shape == square.get());
    EXPECT_TRUE(empty != square.get());
}

TEST(NotNullTest, IsAndAs)
{
    auto circle = std::make_shared<Circle>();
    const NotNull<Shape> shape(circle);

    EXPECT_TRUE(shape.is<Circle>());
    EXPECT_TRUE(shape.is<Shape>());
    EXPECT_FALSE(shape.is<Square>());

    const Nullable<Circle> narrowed = shape.as<Circle>();
    EXPECT_TRUE(static_cast<bool>(narrowed));
    EXPECT_EQ(narrowed.get(), circle);
    EXPECT_EQ(narrowed->tag, 7);

    EXPECT_FALSE(static_cast<bool>(shape.as<Square>()));
}

TEST(NotNullTest, AsSharesOwnership)
{
    auto circle = std::make_shared<Circle>();
    const NotNull<Shape> shape(circle);
    EXPECT_EQ(circle.use_count(), 2);
    {
        const Nullable<Circle> narrowed = shape.as<Circle>();
        EXPECT_EQ(circle.use_count(), 3);
    }
    EXPECT_EQ(circle.use_count(), 2);
}

TEST(NotNullTest, IsAndAsRequireObject)
{
    static_assert(CanNarrow<NotNull<Shape>, Circle>);
    static_assert(!CanNarrow<NotNull<Shape>, Base>);
    static_assert(!CanNarrow<NotNull<Base>, Shape>);
    static_assert(!CanNarrow<NotNull<Base>, Base>);
    static_assert(!CanNarrow<Nullable<Base>, Base>);
}

TEST(NullableTest, IsAndAs)
{
    auto circle = std::make_shared<Circle>();
    const Nullable<Shape> shape(circle);

    EXPECT_TRUE(shape.is<Circle>());
    EXPECT_FALSE(shape.is<Square>());
    EXPECT_EQ(shape.as<Circle>().get(), circle);
    EXPECT_FALSE(static_cast<bool>(shape.as<Square>()));

    const Nullable<Shape> empty;
    EXPECT_FALSE(empty.is<Circle>());
    EXPECT_FALSE(empty.is<Shape>());
    EXPECT_FALSE(static_cast<bool>(empty.as<Circle>()));
}
