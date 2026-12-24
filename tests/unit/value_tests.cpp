#include <gtest/gtest.h>

#include <concepts>
#include <cstdint>
#include <iterator>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

import data.accessor_id;
import data.accessor;
import data.boolean_type;
import data.byte_string_accessor;
import data.byte_string_adaptor;
import data.compatibility;
import data.data_type;
import data.data_type_for;
import data.float_adaptor;
import data.float_accessor;
import data.float_type;
import data.int_adaptor;
import data.int_accessor;
import data.integer_type;
import data.type_id;
import data.type_level;
import data.uint_adaptor;
import data.uint_accessor;
import data.utf8_string_accessor;
import data.utf8_string_adaptor;
import data.value;

namespace {

class IntProvider final : public data::IntAdaptor {
public:
    explicit IntProvider(std::int64_t initial) : value(initial) {}

    void set(const data::IntegerType&, std::int64_t next) override {
        ++set_calls;
        if (fail_set) {
            throw failure;
        }
        value = next;
    }

    auto get(const data::IntegerType&) const -> std::int64_t override {
        ++get_calls;
        if (fail_get) {
            throw failure;
        }
        return value;
    }

    std::int64_t value;
    mutable int get_calls = 0;
    int set_calls = 0;
    bool fail_get = false;
    bool fail_set = false;
    std::runtime_error failure{"value provider failure"};
};

class UIntProvider final : public data::UIntAdaptor {
public:
    explicit UIntProvider(std::uint64_t initial) : value(initial) {}

    void set(const data::IntegerType&, std::uint64_t next) override {
        ++set_calls;
        value = next;
    }

    auto get(const data::IntegerType&) const -> std::uint64_t override {
        ++get_calls;
        return value;
    }

    std::uint64_t value;
    mutable int get_calls = 0;
    int set_calls = 0;
};

class FloatProvider final : public data::FloatAdaptor {
public:
    explicit FloatProvider(double initial) : value(initial) {}

    void set(const data::FloatType&, double next) override {
        ++set_calls;
        value = next;
    }

    auto get(const data::FloatType&) const -> double override {
        ++get_calls;
        return value;
    }

    double value;
    mutable int get_calls = 0;
    int set_calls = 0;
};

class ByteProvider final : public data::ByteStringAdaptor {
public:
    explicit ByteProvider(std::string initial) : value(std::move(initial)) {}

    void set(const data::StringType&, std::string_view next) override {
        ++set_calls;
        value = std::string(next);
    }

    auto get(const data::StringType&) const -> std::string_view override {
        ++get_calls;
        return value;
    }

    std::string value;
    mutable int get_calls = 0;
    int set_calls = 0;
};

class Utf8Provider final : public data::Utf8StringAdaptor {
public:
    explicit Utf8Provider(std::u8string initial) : value(std::move(initial)) {}

    void set(const data::StringType&, std::u8string_view next) override {
        ++set_calls;
        value = std::u8string(next);
    }

    auto get(const data::StringType&) const -> std::u8string_view override {
        ++get_calls;
        return value;
    }

    std::u8string value;
    mutable int get_calls = 0;
    int set_calls = 0;
};

class NoAccessorType final : public data::DataType {
public:
    NoAccessorType() : DataType(data::TypeId::String, data::TypeLevel::Access, true) {}

    auto check_provided(const data::DataType&) const
        -> data::CompatibilityResult override {
        throw std::logic_error("not used");
    }

private:
    auto build_description() const -> std::string override { return "NoAccessor"; }
};

class UnsupportedAccessor : public data::Accessor {
public:
    auto data_type() const -> std::shared_ptr<const data::DataType> override {
        return data::boolean();
    }
};

static_assert(!std::default_initializable<data::Value>);
static_assert(!std::is_move_assignable_v<data::Value>);
static_assert(std::copy_constructible<data::Value>);
static_assert(std::move_constructible<data::Value>);
static_assert(std::is_copy_assignable_v<data::Value>);
static_assert(std::is_nothrow_move_constructible_v<data::Value>);
static_assert(std::constructible_from<data::Value, data::Int&&>);
static_assert(std::constructible_from<data::Value, data::UInt&&>);
static_assert(std::constructible_from<data::Value, data::Float&&>);
static_assert(std::constructible_from<data::Value, data::ByteString&&>);
static_assert(std::constructible_from<data::Value, data::Utf8String&&>);
static_assert(!std::constructible_from<data::Value, data::Int&>);
static_assert(!std::constructible_from<data::Value, const data::Int&>);
static_assert(!std::constructible_from<data::Value, UnsupportedAccessor&&>);
static_assert(!std::constructible_from<data::Value, bool>);
static_assert(data::supported_value_accessor<data::Int>);
static_assert(data::supported_value_accessor<const data::UInt&>);
static_assert(data::supported_value_accessor<data::ByteString>);
static_assert(data::supported_value_accessor<data::Utf8String>);
static_assert(!data::supported_value_accessor<UnsupportedAccessor>);

TEST(ValueTests, DirectConstructionPreservesEveryExactIntegerMapping) {
    struct SignedCase {
        std::int64_t value;
        std::shared_ptr<const data::DataType> type;
    };
    const SignedCase signed_cases[] = {
        {std::numeric_limits<std::int8_t>::min(), data::int8()},
        {std::numeric_limits<std::int16_t>::max(), data::int16()},
        {-42, data::int32()},
        {std::numeric_limits<std::int64_t>::max(), data::int64()},
    };

    data::Value int8_value(std::numeric_limits<std::int8_t>::min());
    data::Value int16_value(std::numeric_limits<std::int16_t>::max());
    data::Value int32_value(std::int32_t{-42});
    data::Value int64_value(std::numeric_limits<std::int64_t>::max());
    const data::Value* signed_values[] = {
        &int8_value, &int16_value, &int32_value, &int64_value,
    };
    for (std::size_t index = 0; index < std::size(signed_cases); ++index) {
        EXPECT_EQ(signed_values[index]->data_type(), signed_cases[index].type);
        EXPECT_EQ(signed_values[index]->as<data::Int>().get(), signed_cases[index].value);
    }

    data::Value uint8_value(std::numeric_limits<std::uint8_t>::max());
    data::Value uint16_value(std::uint16_t{17});
    data::Value uint32_value(std::numeric_limits<std::uint32_t>::max());
    data::Value uint64_value(std::numeric_limits<std::uint64_t>::max());
    EXPECT_EQ(uint8_value.data_type(), data::uint8());
    EXPECT_EQ(uint16_value.data_type(), data::uint16());
    EXPECT_EQ(uint32_value.data_type(), data::uint32());
    EXPECT_EQ(uint64_value.data_type(), data::uint64());
    EXPECT_EQ(uint8_value.as<data::UInt>().get(), std::numeric_limits<std::uint8_t>::max());
    EXPECT_EQ(uint16_value.as<data::UInt>().get(), 17);
    EXPECT_EQ(uint32_value.as<data::UInt>().get(), std::numeric_limits<std::uint32_t>::max());
    EXPECT_EQ(uint64_value.as<data::UInt>().get(), std::numeric_limits<std::uint64_t>::max());
}

TEST(ValueTests, DirectConstructionPreservesFloatingMappingsAndRejectsNonFinite) {
    data::Value narrow(std::numeric_limits<float>::max());
    data::Value wide(-12.5);
    EXPECT_EQ(narrow.data_type(), data::float32());
    EXPECT_DOUBLE_EQ(narrow.as<data::Float>().get(), std::numeric_limits<float>::max());
    EXPECT_EQ(wide.data_type(), data::float64());
    EXPECT_DOUBLE_EQ(wide.as<data::Float>().get(), -12.5);

    EXPECT_THROW(
        {
            data::Value value(std::numeric_limits<float>::quiet_NaN());
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            data::Value value(std::numeric_limits<float>::infinity());
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            data::Value value(std::numeric_limits<double>::quiet_NaN());
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            data::Value value(-std::numeric_limits<double>::infinity());
        },
        std::invalid_argument);
}

TEST(ValueTests, DataTypeConstructionCreatesExactEmbeddedZero) {
    struct Case {
        std::shared_ptr<const data::DataType> type;
        data::AccessorId identifier;
    };
    const Case cases[] = {
        {data::int8(), data::AccessorId::Int},
        {data::int16(), data::AccessorId::Int},
        {data::int32(), data::AccessorId::Int},
        {data::int64(), data::AccessorId::Int},
        {data::uint8(), data::AccessorId::UInt},
        {data::uint16(), data::AccessorId::UInt},
        {data::uint32(), data::AccessorId::UInt},
        {data::uint64(), data::AccessorId::UInt},
        {data::float32(), data::AccessorId::Float},
        {data::float64(), data::AccessorId::Float},
    };

    for (const auto& test_case : cases) {
        data::Value value(test_case.type);
        EXPECT_EQ(value.data_type(), test_case.type);
        EXPECT_EQ(value.data_type()->accessor_id(), test_case.identifier);
        switch (test_case.identifier) {
            case data::AccessorId::Int:
                EXPECT_EQ(value.as<data::Int>().get(), 0);
                break;
            case data::AccessorId::UInt:
                EXPECT_EQ(value.as<data::UInt>().get(), 0);
                break;
            case data::AccessorId::Float:
                EXPECT_DOUBLE_EQ(value.as<data::Float>().get(), 0.0);
                break;
            default:
                FAIL() << "Unexpected accessor";
        }
    }
}

TEST(ValueTests, DataTypeConstructionRejectsInvalidAndUnsupportedTypes) {
    EXPECT_THROW(data::Value(std::shared_ptr<const data::DataType>{}), std::invalid_argument);
    EXPECT_THROW(data::Value(std::shared_ptr<const data::DataType>(data::integer())),
                 std::invalid_argument);
    EXPECT_THROW(data::Value(std::shared_ptr<const data::DataType>(data::floating())),
                 std::invalid_argument);

    try {
        data::Value value(data::boolean());
        FAIL() << "Expected unsupported accessor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Value does not support the Boolean accessor.");
    }

    try {
        data::Value value(std::make_shared<const NoAccessorType>());
        FAIL() << "Expected missing identifier rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Value type must have an accessor identifier.");
    }
}

TEST(ValueTests, AccessorMoveTransfersStateAndProviderWithoutReading) {
    data::Int embedded(std::int64_t{7});
    data::Value embedded_value(std::move(embedded));
    EXPECT_EQ(embedded_value.data_type(), data::int64());
    EXPECT_EQ(embedded_value.as<data::Int>().get(), 7);

    auto provider = std::make_unique<IntProvider>(12);
    auto* raw = provider.get();
    data::Int provided(std::move(provider), data::int8());
    provided.set_read_only();
    data::Value provided_value(std::move(provided));
    EXPECT_EQ(raw->get_calls, 0);
    EXPECT_TRUE(provided_value.as<data::Int>().is_read_only());
    EXPECT_EQ(provided_value.as<data::Int>().get(), 12);
    EXPECT_EQ(raw->get_calls, 1);

    data::Value unsigned_value(data::UInt(std::uint64_t{9}));
    data::Value float_value(data::Float(2.5));
    EXPECT_EQ(unsigned_value.as<data::UInt>().get(), 9);
    EXPECT_DOUBLE_EQ(float_value.as<data::Float>().get(), 2.5);

    auto uint_provider = std::make_unique<UIntProvider>(13);
    auto* uint_raw = uint_provider.get();
    data::UInt uint_provided(std::move(uint_provider), data::uint16());
    uint_provided.set_read_only();
    data::Value uint_provided_value(std::move(uint_provided));
    EXPECT_EQ(uint_raw->get_calls, 0);
    EXPECT_TRUE(uint_provided_value.as<data::UInt>().is_read_only());

    auto float_provider = std::make_unique<FloatProvider>(3.5);
    auto* float_raw = float_provider.get();
    data::Float float_provided(std::move(float_provider), data::float32());
    float_provided.set_read_only();
    data::Value float_provided_value(std::move(float_provided));
    EXPECT_EQ(float_raw->get_calls, 0);
    EXPECT_TRUE(float_provided_value.as<data::Float>().is_read_only());
}

TEST(ValueTests, CopySnapshotsProviderAndMoveTransfersOwnership) {
    auto provider = std::make_unique<IntProvider>(8);
    auto* raw = provider.get();
    data::Value source(data::Int(std::move(provider), data::int8()));
    data::Value copy(source);
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(copy.data_type(), data::int8());
    EXPECT_EQ(copy.as<data::Int>().get(), 8);
    EXPECT_FALSE(copy.as<data::Int>().is_read_only());

    raw->value = 11;
    EXPECT_EQ(copy.as<data::Int>().get(), 8);
    const int reads_before_move = raw->get_calls;
    data::Value moved(std::move(source));
    EXPECT_EQ(raw->get_calls, reads_before_move);
    EXPECT_EQ(moved.as<data::Int>().get(), 11);
}

TEST(ValueTests, CopyAndMoveWorkForAllConcreteKinds) {
    data::Value int_value(std::int16_t{-3});
    data::Value int_copy(int_value);
    EXPECT_EQ(int_copy.as<data::Int>().get(), -3);
    data::Value int_moved(std::move(int_value));
    EXPECT_EQ(int_moved.as<data::Int>().get(), -3);

    data::Value uint_value(std::uint32_t{5});
    data::Value uint_copy(uint_value);
    data::Value uint_moved(std::move(uint_value));
    EXPECT_EQ(uint_copy.as<data::UInt>().get(), 5);
    EXPECT_EQ(uint_moved.as<data::UInt>().get(), 5);

    data::Value float_value(float{4.5F});
    data::Value float_copy(float_value);
    data::Value float_moved(std::move(float_value));
    EXPECT_DOUBLE_EQ(float_copy.as<data::Float>().get(), 4.5);
    EXPECT_DOUBLE_EQ(float_moved.as<data::Float>().get(), 4.5);
}

TEST(ValueTests, MatchingAssignmentRetainsDestinationTypeAndStorage) {
    auto provider = std::make_unique<IntProvider>(0);
    auto* raw = provider.get();
    data::Value destination(data::Int(std::move(provider), data::int8()));
    data::Value source(std::int16_t{99});
    destination = source;
    EXPECT_EQ(destination.data_type(), data::int8());
    EXPECT_EQ(destination.as<data::Int>().get(), 99);
    EXPECT_EQ(raw->set_calls, 1);

    auto uint_provider = std::make_unique<UIntProvider>(0);
    auto* uint_raw = uint_provider.get();
    data::Value uint_destination(data::UInt(std::move(uint_provider), data::uint8()));
    data::Value uint_source(std::uint16_t{200});
    uint_destination = uint_source;
    EXPECT_EQ(uint_destination.data_type(), data::uint8());
    EXPECT_EQ(uint_destination.as<data::UInt>().get(), 200);
    EXPECT_EQ(uint_raw->set_calls, 1);

    auto float_provider = std::make_unique<FloatProvider>(0.0);
    auto* float_raw = float_provider.get();
    data::Value float_destination(data::Float(std::move(float_provider), data::float32()));
    data::Value float_source(double{6.25});
    float_destination = float_source;
    EXPECT_EQ(float_destination.data_type(), data::float32());
    EXPECT_DOUBLE_EQ(float_destination.as<data::Float>().get(), 6.25);
    EXPECT_EQ(float_raw->set_calls, 1);
}

TEST(ValueTests, UnlikeAssignmentRejectsBeforeReadingEitherProvider) {
    auto int_provider = std::make_unique<IntProvider>(4);
    auto* int_raw = int_provider.get();
    data::Value destination(data::Int(std::move(int_provider), data::int16()));
    auto uint_provider = std::make_unique<UIntProvider>(5);
    auto* uint_raw = uint_provider.get();
    data::Value source(data::UInt(std::move(uint_provider), data::uint8()));

    try {
        destination = source;
        FAIL() << "Expected unlike-kind assignment rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(
            error.what(),
            "Value of data type Integer(encoding: Unsigned, storage: 8 bits) cannot be "
            "assigned to a value of data type Integer(encoding: Signed, storage: 16 bits).");
    }
    EXPECT_EQ(int_raw->get_calls, 0);
    EXPECT_EQ(int_raw->set_calls, 0);
    EXPECT_EQ(uint_raw->get_calls, 0);
    EXPECT_EQ(uint_raw->set_calls, 0);
}

TEST(ValueTests, ReadOnlyAssignmentRejectsBeforeSourceRead) {
    auto provider = std::make_unique<IntProvider>(4);
    auto* raw = provider.get();
    data::Value source(data::Int(std::move(provider), data::int8()));
    data::Value destination(std::int64_t{1});
    destination.as<data::Int>().set_read_only();
    EXPECT_THROW(destination = source, std::invalid_argument);
    EXPECT_EQ(raw->get_calls, 0);
}

TEST(ValueTests, AssignmentRangeFailureRollsBackDestination) {
    data::Value destination(data::int8());
    destination.as<data::Int>().set(100);
    data::Value source(std::int16_t{128});
    EXPECT_THROW(destination = source, std::invalid_argument);
    EXPECT_EQ(destination.data_type(), data::int8());
    EXPECT_EQ(destination.as<data::Int>().get(), 100);
}

TEST(ValueTests, ProviderFailureIdentityPropagatesFromAssignment) {
    data::Value source(std::int64_t{8});
    auto provider = std::make_unique<IntProvider>(1);
    auto* raw = provider.get();
    raw->fail_set = true;
    data::Value destination(data::Int(std::move(provider), data::int64()));

    try {
        destination = source;
        FAIL() << "Expected provider failure";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "value provider failure");
    }
    EXPECT_EQ(raw->value, 1);
}

TEST(ValueTests, NarrowingReturnsExactMutableAndConstReferences) {
    data::Value value(std::int32_t{4});
    auto* mutable_accessor = &value.as<data::Int>();
    mutable_accessor->set(9);
    EXPECT_EQ(value.as<data::Int>().get(), 9);

    const data::Value& immutable = value;
    const auto* const_accessor = &immutable.as<data::Int>();
    EXPECT_EQ(const_accessor, mutable_accessor);
    EXPECT_EQ(const_accessor->get(), 9);
}

TEST(ValueTests, EveryUnlikeNarrowingUsesExactDiagnosticBeforeCast) {
    data::Value integer(std::int8_t{1});
    data::Value floating(float{1.0F});
    try {
        static_cast<void>(integer.as<data::UInt>());
        FAIL() << "Expected mismatch";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Value is a Int, not a UInt.");
    }
    try {
        static_cast<void>(floating.as<data::Int>());
        FAIL() << "Expected mismatch";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Value is a Float, not a Int.");
    }

    const data::Value& const_integer = integer;
    EXPECT_THROW(
        {
            const auto& ignored = const_integer.as<data::Float>();
            static_cast<void>(ignored);
        },
        std::invalid_argument);
}

TEST(ValueTests, DirectStringViewsUsePredefinedTypesAndIndependentStorage) {
    const std::string_view bytes("A\0B\xff", 4);
    const std::u8string_view text(u8"A\0\u00e9", 4);

    data::Value byte_value(bytes);
    data::Value utf8_value(text);

    EXPECT_EQ(byte_value.data_type(), data::byte_string());
    EXPECT_EQ(byte_value.as<data::ByteString>().get(), bytes);
    EXPECT_EQ(utf8_value.data_type(), data::utf8_string());
    EXPECT_EQ(utf8_value.as<data::Utf8String>().get(), text);
}

TEST(ValueTests, StringTypesConstructExactAccessors) {
    const auto byte_type = data::make_string(
        data::StringEncoding::Byte,
        data::Storage(data::Storage::Mode::FixedCapacity, 8));
    const auto utf8_type = data::make_string(
        data::StringEncoding::Utf8,
        data::Storage(data::Storage::Mode::InitialCapacity, 8));

    data::Value byte_value{std::shared_ptr<const data::DataType>(byte_type)};
    data::Value utf8_value{std::shared_ptr<const data::DataType>(utf8_type)};
    EXPECT_EQ(byte_value.data_type(), byte_type);
    EXPECT_EQ(byte_value.as<data::ByteString>().string_type(), byte_type);
    EXPECT_EQ(utf8_value.data_type(), utf8_type);
    EXPECT_EQ(utf8_value.as<data::Utf8String>().string_type(), utf8_type);
}

TEST(ValueTests, StringCopyMoveAndAssignmentPreserveOwnershipRules) {
    auto byte_adaptor = std::make_unique<ByteProvider>("snapshot");
    auto* byte_raw = byte_adaptor.get();
    data::Value source(data::ByteString(std::move(byte_adaptor), data::byte_string()));
    data::Value copy(source);
    EXPECT_EQ(byte_raw->get_calls, 1);
    byte_raw->value = "changed";
    EXPECT_EQ(copy.as<data::ByteString>().get(), "snapshot");

    data::Value moved(std::move(source));
    const int reads_before_move = byte_raw->get_calls;
    EXPECT_EQ(byte_raw->get_calls, reads_before_move);
    EXPECT_EQ(moved.as<data::ByteString>().get(), "changed");

    const auto destination_type = data::make_string(
        data::StringEncoding::Byte,
        data::Storage(data::Storage::Mode::InitialCapacity, 2));
    auto destination_adaptor = std::make_unique<ByteProvider>("old");
    auto* destination_raw = destination_adaptor.get();
    data::Value destination(
        data::ByteString(std::move(destination_adaptor), destination_type));
    destination = copy;
    EXPECT_EQ(destination.data_type(), destination_type);
    EXPECT_EQ(destination.as<data::ByteString>().get(), "snapshot");
    EXPECT_EQ(destination_raw->set_calls, 1);

    auto utf8_adaptor = std::make_unique<Utf8Provider>(u8"utf8");
    auto* utf8_raw = utf8_adaptor.get();
    data::Value utf8_source(
        data::Utf8String(std::move(utf8_adaptor), data::utf8_string()));
    data::Value utf8_destination(std::u8string_view{u8"old"});
    utf8_destination = utf8_source;
    EXPECT_EQ(utf8_destination.as<data::Utf8String>().get(), u8"utf8");
    EXPECT_EQ(utf8_raw->get_calls, 1);
}

TEST(ValueTests, UnlikeStringAssignmentAndNarrowingRejectBeforeProviderCalls) {
    auto byte_adaptor = std::make_unique<ByteProvider>("bytes");
    auto* byte_raw = byte_adaptor.get();
    data::Value byte(
        data::ByteString(std::move(byte_adaptor), data::byte_string()));
    auto utf8_adaptor = std::make_unique<Utf8Provider>(u8"text");
    auto* utf8_raw = utf8_adaptor.get();
    data::Value utf8(
        data::Utf8String(std::move(utf8_adaptor), data::utf8_string()));

    EXPECT_THROW(
        byte = utf8,
        std::invalid_argument);
    EXPECT_EQ(byte_raw->get_calls, 0);
    EXPECT_EQ(byte_raw->set_calls, 0);
    EXPECT_EQ(utf8_raw->get_calls, 0);
    EXPECT_EQ(utf8_raw->set_calls, 0);

    try {
        static_cast<void>(byte.as<data::Utf8String>());
        FAIL() << "Expected string narrowing mismatch";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Value is a ByteString, not a Utf8String.");
    }
}

TEST(ValueTests, StringReadOnlyAssignmentRejectsBeforeSourceRead) {
    auto source_adaptor = std::make_unique<ByteProvider>("source");
    auto* source_raw = source_adaptor.get();
    data::Value source(
        data::ByteString(std::move(source_adaptor), data::byte_string()));
    data::Value destination(std::string_view{"old"});
    destination.as<data::ByteString>().set_read_only();

    EXPECT_THROW(destination = source, std::invalid_argument);
    EXPECT_EQ(source_raw->get_calls, 0);
    EXPECT_EQ(destination.as<data::ByteString>().get(), "old");
}

}  // namespace
