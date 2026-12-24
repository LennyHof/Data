#include <gtest/gtest.h>

#include <compare>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

import data.storage;
import data.string_type;
import data.utf8_string_accessor;
import data.utf8_string_adaptor;

namespace {

class Utf8Adaptor final : public data::Utf8StringAdaptor {
public:
    explicit Utf8Adaptor(std::u8string value = {}) : value_(std::move(value)) {}

    void set(const data::StringType& type, std::u8string_view value) override {
        ++set_calls;
        set_type = &type;
        if (fail_set) {
            throw failure;
        }
        value_ = std::u8string(value);
    }

    auto get(const data::StringType& type) const -> std::u8string_view override {
        ++get_calls;
        get_type = &type;
        if (fail_get) {
            throw failure;
        }
        return value_;
    }

    std::u8string value_;
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::StringType* get_type = nullptr;
    const data::StringType* set_type = nullptr;
    bool fail_get = false;
    bool fail_set = false;
    std::runtime_error failure{"UTF-8 adaptor failure"};
};

auto utf8_type(data::Storage::Mode mode, std::size_t value)
    -> std::shared_ptr<const data::StringType> {
    return data::make_string(data::StringEncoding::Utf8,
                             data::Storage(mode, value));
}

TEST(Utf8StringAccessorTests, ValidatesTypeThenAdaptorWithExactDiagnostics) {
    EXPECT_THROW(
        {
            try {
                data::Utf8String(std::make_unique<Utf8Adaptor>(),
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
                data::Utf8String(std::make_unique<Utf8Adaptor>(), data::string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "String type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::Utf8String(std::unique_ptr<data::Utf8StringAdaptor>{},
                                 data::byte_string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "String type encoding must be Utf8.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::Utf8String(std::unique_ptr<data::Utf8StringAdaptor>{},
                                 data::utf8_string());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Adaptor must not be null.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(Utf8StringAccessorTests, DefaultStoragePreservesExactCodeUnits) {
    const auto type = utf8_type(data::Storage::Mode::FixedCapacity, 8);
    data::Utf8String value(type);
    EXPECT_EQ(value.string_type(), type);
    EXPECT_EQ(value.data_type(), type);
    EXPECT_TRUE(value.get().empty());

    const std::u8string_view embedded(u8"A\0\u00e9", 4);
    value.set(embedded);
    EXPECT_EQ(value.get(), embedded);
}

TEST(Utf8StringAccessorTests, FixedCapacityRejectsOverflowBeforeDelegation) {
    const auto type = utf8_type(data::Storage::Mode::FixedCapacity, 3);
    auto adaptor = std::make_unique<Utf8Adaptor>(u8"old");
    auto* raw = adaptor.get();
    data::Utf8String value(std::move(adaptor), type);

    value.set(u8"abc");
    EXPECT_THROW(value.set(u8"abcd"), std::invalid_argument);
    EXPECT_EQ(raw->value_, u8"abc");
    EXPECT_EQ(raw->set_calls, 1);
}

TEST(Utf8StringAccessorTests, InitialAndVariableStorageCanGrow) {
    const auto initial = utf8_type(data::Storage::Mode::InitialCapacity, 1);
    data::Utf8String hinted(initial);
    hinted.set(u8"\U0001F642\U0001F642");
    EXPECT_EQ(hinted.get(), u8"\U0001F642\U0001F642");

    data::Utf8String variable(data::utf8_string());
    variable.set(u8"");
    EXPECT_TRUE(variable.get().empty());
    variable.set(u8"longer");
    EXPECT_EQ(variable.get(), u8"longer");
}

TEST(Utf8StringAccessorTests, DelegatesExactTypeOnceAndPreservesFailures) {
    const auto type = data::utf8_string();
    auto adaptor = std::make_unique<Utf8Adaptor>(u8"before");
    auto* raw = adaptor.get();
    data::Utf8String value(std::move(adaptor), type);

    EXPECT_EQ(value.get(), u8"before");
    value.set(u8"after");
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->get_type, type.get());
    EXPECT_EQ(raw->set_type, type.get());

    raw->fail_get = true;
    EXPECT_THROW(static_cast<void>(value.get()), std::runtime_error);
    raw->fail_get = false;
    raw->fail_set = true;
    EXPECT_THROW(value.set(u8"failure"), std::runtime_error);
    EXPECT_EQ(raw->value_, u8"after");
}

TEST(Utf8StringAccessorTests, ComparisonsUseCurrentValues) {
    data::Utf8String lower(data::utf8_string());
    data::Utf8String same(data::utf8_string());
    data::Utf8String higher(data::utf8_string());
    lower.set(u8"a");
    same.set(u8"a");
    higher.set(u8"\u00e9");

    EXPECT_TRUE(lower == same);
    EXPECT_TRUE(lower != higher);
    EXPECT_TRUE(lower < higher);
    EXPECT_TRUE(lower <= same);
    EXPECT_TRUE(higher > lower);
    EXPECT_TRUE(higher >= same);
}

TEST(Utf8StringAccessorTests, CopyIsIndependentAndMoveTransfersOwnership) {
    auto adaptor = std::make_unique<Utf8Adaptor>(u8"snapshot");
    auto* raw = adaptor.get();
    data::Utf8String source(std::move(adaptor), data::utf8_string());
    data::Utf8String copy(source);
    EXPECT_EQ(raw->get_calls, 1);
    raw->value_ = u8"changed";
    EXPECT_EQ(copy.get(), u8"snapshot");
    EXPECT_FALSE(copy.is_read_only());

    source.set_read_only();
    const int reads_before_move = raw->get_calls;
    data::Utf8String moved(std::move(source));
    EXPECT_EQ(raw->get_calls, reads_before_move);
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_EQ(moved.get(), u8"changed");
}

TEST(Utf8StringAccessorTests, AssignmentAndReadOnlyValidateBeforeDelegation) {
    auto source_adaptor = std::make_unique<Utf8Adaptor>(u8"source");
    auto* source_raw = source_adaptor.get();
    data::Utf8String source(std::move(source_adaptor), data::utf8_string());
    auto destination_adaptor = std::make_unique<Utf8Adaptor>(u8"old");
    auto* destination_raw = destination_adaptor.get();
    const auto destination_type =
        utf8_type(data::Storage::Mode::FixedCapacity, 8);
    data::Utf8String destination(std::move(destination_adaptor), destination_type);

    destination = source;
    EXPECT_EQ(destination.get(), u8"source");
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
