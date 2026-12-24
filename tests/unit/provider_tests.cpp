#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

import data.byte_string_accessor;
import data.byte_string_adaptor;
import data.provider;
import data.storage;
import data.string_type;
import data.utf8_string_accessor;
import data.utf8_string_adaptor;

namespace {

class CountingByteAdaptor final : public data::ByteStringAdaptor {
public:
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

    std::string value_{"initial"};
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::StringType* get_type = nullptr;
    const data::StringType* set_type = nullptr;
    bool fail_get = false;
    bool fail_set = false;
    std::runtime_error failure{"provider adaptor failure"};
};

class CountingUtf8Adaptor final : public data::Utf8StringAdaptor {
public:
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

    std::u8string value_{u8"initial"};
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::StringType* get_type = nullptr;
    const data::StringType* set_type = nullptr;
    bool fail_get = false;
    bool fail_set = false;
    std::runtime_error failure{"provider adaptor failure"};
};

class TestProvider final : public data::Provider {
public:
    auto make_byte_string(std::shared_ptr<const data::StringType> type) const
        -> std::unique_ptr<data::ByteStringAdaptor> override {
        ++byte_calls;
        byte_type = type;
        if (fail_byte_factory) {
            throw factory_failure;
        }
        auto adaptor = std::make_unique<CountingByteAdaptor>();
        last_byte = adaptor.get();
        return adaptor;
    }

    auto make_utf8_string(std::shared_ptr<const data::StringType> type) const
        -> std::unique_ptr<data::Utf8StringAdaptor> override {
        ++utf8_calls;
        utf8_type = type;
        if (fail_utf8_factory) {
            throw factory_failure;
        }
        auto adaptor = std::make_unique<CountingUtf8Adaptor>();
        last_utf8 = adaptor.get();
        return adaptor;
    }

    mutable int byte_calls = 0;
    mutable int utf8_calls = 0;
    mutable CountingByteAdaptor* last_byte = nullptr;
    mutable CountingUtf8Adaptor* last_utf8 = nullptr;
    mutable std::shared_ptr<const data::StringType> byte_type;
    mutable std::shared_ptr<const data::StringType> utf8_type;
    bool fail_byte_factory = false;
    bool fail_utf8_factory = false;
    std::runtime_error factory_failure{"provider factory failure"};
};

TEST(ProviderTests, FactoriesTransferFreshExclusiveAdaptorsForExactTypes) {
    TestProvider provider;
    const auto byte = data::byte_string();
    const auto utf8 = data::utf8_string();

    auto first = provider.make_byte_string(byte);
    auto second = provider.make_byte_string(byte);
    auto text = provider.make_utf8_string(utf8);

    EXPECT_NE(first, nullptr);
    EXPECT_NE(second, nullptr);
    EXPECT_NE(first.get(), second.get());
    EXPECT_NE(text, nullptr);
    EXPECT_EQ(provider.byte_calls, 2);
    EXPECT_EQ(provider.utf8_calls, 1);
    EXPECT_EQ(provider.byte_type, byte);
    EXPECT_EQ(provider.utf8_type, utf8);
}

TEST(ProviderTests, FactoryFailuresPropagateUnchanged) {
    TestProvider provider;
    provider.fail_byte_factory = true;
    provider.fail_utf8_factory = true;

    EXPECT_THROW(
        {
            try {
                static_cast<void>(provider.make_byte_string(data::byte_string()));
            } catch (const std::runtime_error& error) {
                EXPECT_STREQ(error.what(), "provider factory failure");
                throw;
            }
        },
        std::runtime_error);
    EXPECT_THROW(
        static_cast<void>(provider.make_utf8_string(data::utf8_string())),
        std::runtime_error);
}

TEST(ProviderTests, AccessorsDelegateOnceAndPropagateAdaptorFailures) {
    TestProvider provider;
    auto byte_adaptor = provider.make_byte_string(data::byte_string());
    auto* raw_byte = static_cast<CountingByteAdaptor*>(byte_adaptor.get());
    data::ByteString byte(std::move(byte_adaptor), data::byte_string());
    EXPECT_EQ(byte.get(), "initial");
    byte.set("next");
    EXPECT_EQ(raw_byte->get_calls, 1);
    EXPECT_EQ(raw_byte->set_calls, 1);

    auto utf8_adaptor = provider.make_utf8_string(data::utf8_string());
    auto* raw_utf8 = static_cast<CountingUtf8Adaptor*>(utf8_adaptor.get());
    data::Utf8String utf8(std::move(utf8_adaptor), data::utf8_string());
    EXPECT_EQ(utf8.get(), u8"initial");
    utf8.set(u8"next");
    EXPECT_EQ(raw_utf8->get_calls, 1);
    EXPECT_EQ(raw_utf8->set_calls, 1);

    raw_byte->fail_set = true;
    EXPECT_THROW(byte.set("failed"), std::runtime_error);
    raw_utf8->fail_get = true;
    EXPECT_THROW(static_cast<void>(utf8.get()), std::runtime_error);
}

TEST(ProviderTests, InvalidOrReadOnlyUpdatesNeverDelegate) {
    auto byte_adaptor = std::make_unique<CountingByteAdaptor>();
    auto* byte_raw = byte_adaptor.get();
    const auto byte_type = data::make_string(
        data::StringEncoding::Byte,
        data::Storage(data::Storage::Mode::FixedCapacity, 2));
    data::ByteString byte(std::move(byte_adaptor), byte_type);
    EXPECT_THROW(byte.set("123"), std::invalid_argument);
    EXPECT_EQ(byte_raw->set_calls, 0);
    byte.set_read_only();
    EXPECT_THROW(byte.set("ok"), std::invalid_argument);
    EXPECT_EQ(byte_raw->set_calls, 0);

    auto utf8_adaptor = std::make_unique<CountingUtf8Adaptor>();
    auto* utf8_raw = utf8_adaptor.get();
    const auto utf8_type = data::make_string(
        data::StringEncoding::Utf8,
        data::Storage(data::Storage::Mode::FixedCapacity, 2));
    data::Utf8String utf8(std::move(utf8_adaptor), utf8_type);
    EXPECT_THROW(utf8.set(u8"123"), std::invalid_argument);
    EXPECT_EQ(utf8_raw->set_calls, 0);
    utf8.set_read_only();
    EXPECT_THROW(utf8.set(u8"ok"), std::invalid_argument);
    EXPECT_EQ(utf8_raw->set_calls, 0);
}

}  // namespace
