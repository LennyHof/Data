#include <gtest/gtest.h>

#include <compare>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

import data.byte_string_accessor;
import data.byte_string_adaptor;
import data.storage;
import data.string_type;

namespace {

class ByteAdaptor final : public data::ByteStringAdaptor {
public:
    explicit ByteAdaptor(std::string value = {}) : value_(std::move(value)) {}

    void set(const data::StringType& type, std::string_view value) override {
        ++set_calls;
        set_type = &type;
        if (fail_set) {
            throw failure;
        }
        value_ = std::string(value);
    }

    auto get(const data::StringType& type) const -> std::string_view override {
        ++get_calls;
        get_type = &type;
        if (fail_get) {
            throw failure;
        }
        return value_;
    }

    std::string value_;
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::StringType* get_type = nullptr;
    const data::StringType* set_type = nullptr;
    bool fail_get = false;
    bool fail_set = false;
    std::runtime_error failure{"byte adaptor failure"};
};

auto byte_type(data::Storage::Mode mode, std::size_t value)
    -> std::shared_ptr<const data::StringType> {
    return data::make_string(data::StringEncoding::Byte,
                             data::Storage(mode, value));
}

TEST(ByteStringAccessorTests, ValidatesTypeThenAdaptorWithExactDiagnostics) {
    EXPECT_THROW(
        {
            try {
                data::ByteString(std::make_unique<ByteAdaptor>(),
                                 std::shared_ptr<const data::StringType>{});
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "String type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::ByteString(std::make_unique<ByteAdaptor>(), data::string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "String type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::ByteString(std::unique_ptr<data::ByteStringAdaptor>{},
                                 data::utf8_string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "String type encoding must be Byte.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::ByteString(std::unique_ptr<data::ByteStringAdaptor>{},
                                 data::byte_string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Adaptor must not be null.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(ByteStringAccessorTests, DefaultStorageRetainsExactTypeAndBytes) {
    const auto type = byte_type(data::Storage::Mode::FixedSize, 4);
    data::ByteString value(type);
    EXPECT_EQ(value.string_type(), type);
    EXPECT_EQ(value.data_type(), type);
    EXPECT_EQ(value.get(), std::string_view("\0\0\0\0", 4));

    value.set(std::string_view("A\0B\377", 4));
    EXPECT_EQ(value.get(), std::string_view("A\0B\377", 4));
}

TEST(ByteStringAccessorTests, FixedModesRejectOverflowBeforeDelegation) {
    for (const auto mode : {data::Storage::Mode::FixedSize,
                            data::Storage::Mode::FixedCapacity}) {
        const auto type = byte_type(mode, 3);
        auto adaptor = std::make_unique<ByteAdaptor>("old");
        auto* raw = adaptor.get();
        data::ByteString value(std::move(adaptor), type);

        value.set("abc");
        EXPECT_THROW(value.set("abcd"), std::invalid_argument);
        EXPECT_EQ(raw->value_, "abc");
        EXPECT_EQ(raw->set_calls, 1);
    }
}

TEST(ByteStringAccessorTests, CapacityHintsAndVariableStorageCanGrow) {
    data::ByteString hinted(byte_type(data::Storage::Mode::InitialCapacity, 1));
    hinted.set("longer");
    EXPECT_EQ(hinted.get(), "longer");

    {
        data::ByteString value(data::byte_string());
        value.set("longer");
        EXPECT_EQ(value.get(), "longer");
    }

    data::ByteString variable(data::byte_string());
    variable.set("");
    EXPECT_TRUE(variable.get().empty());
}

TEST(ByteStringAccessorTests, DelegatesExactTypeOnceAndPreservesFailures) {
    const auto type = data::byte_string();
    auto adaptor = std::make_unique<ByteAdaptor>("before");
    auto* raw = adaptor.get();
    data::ByteString value(std::move(adaptor), type);

    EXPECT_EQ(value.get(), "before");
    value.set("after");
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->get_type, type.get());
    EXPECT_EQ(raw->set_type, type.get());

    raw->fail_get = true;
    EXPECT_THROW(static_cast<void>(value.get()), std::runtime_error);
    raw->fail_get = false;
    raw->fail_set = true;
    EXPECT_THROW(value.set("failure"), std::runtime_error);
    EXPECT_EQ(raw->value_, "after");
}

TEST(ByteStringAccessorTests, ComparisonsUseCurrentValues) {
    data::ByteString lower(data::byte_string());
    data::ByteString same(data::byte_string());
    data::ByteString higher(data::byte_string());
    lower.set("a");
    same.set("a");
    higher.set("b");

    EXPECT_TRUE(lower == same);
    EXPECT_TRUE(lower != higher);
    EXPECT_TRUE(lower < higher);
    EXPECT_TRUE(lower <= same);
    EXPECT_TRUE(higher > lower);
    EXPECT_TRUE(higher >= same);
}

TEST(ByteStringAccessorTests, CopyIsIndependentAndMoveTransfersOwnership) {
    auto adaptor = std::make_unique<ByteAdaptor>("snapshot");
    auto* raw = adaptor.get();
    data::ByteString source(std::move(adaptor), data::byte_string());
    data::ByteString copy(source);
    EXPECT_EQ(raw->get_calls, 1);
    raw->value_ = "changed";
    EXPECT_EQ(copy.get(), "snapshot");
    EXPECT_FALSE(copy.is_read_only());

    source.set_read_only();
    const int reads_before_move = raw->get_calls;
    data::ByteString moved(std::move(source));
    EXPECT_EQ(raw->get_calls, reads_before_move);
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_EQ(moved.get(), "changed");
}

TEST(ByteStringAccessorTests, AssignmentAndReadOnlyValidateBeforeDelegation) {
    auto source_adaptor = std::make_unique<ByteAdaptor>("source");
    auto* source_raw = source_adaptor.get();
    data::ByteString source(std::move(source_adaptor), data::byte_string());
    auto destination_adaptor = std::make_unique<ByteAdaptor>("old");
    auto* destination_raw = destination_adaptor.get();
    const auto destination_type =
        byte_type(data::Storage::Mode::FixedCapacity, 8);
    data::ByteString destination(std::move(destination_adaptor), destination_type);

    destination = source;
    EXPECT_EQ(destination.get(), "source");
    EXPECT_EQ(destination.string_type(), destination_type);
    EXPECT_EQ(source_raw->get_calls, 1);
    EXPECT_EQ(destination_raw->set_calls, 1);

    destination.set_read_only();
    EXPECT_THROW(destination = source, std::invalid_argument);
    EXPECT_EQ(source_raw->get_calls, 1);
    source = source;
    EXPECT_EQ(source_raw->get_calls, 1);
    EXPECT_EQ(source_raw->set_calls, 0);
}

}  // namespace
