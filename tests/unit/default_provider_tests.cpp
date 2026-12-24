#include <gtest/gtest.h>

#include <future>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

import data.default_provider;
import data.default_byte_string_adaptor;
import data.default_utf8_string_adaptor;
import data.provider;
import data.storage;
import data.string_type;

namespace {

TEST(DefaultProviderTests, RepeatedAndConcurrentAccessHasStableIdentity) {
    const auto* first = &data::default_provider();
    std::vector<std::future<const data::Provider*>> results;
    for (int index = 0; index < 8; ++index) {
        results.push_back(std::async(std::launch::async, [] {
            return &data::default_provider();
        }));
    }
    for (auto& result : results) {
        EXPECT_EQ(result.get(), first);
    }
    EXPECT_EQ(&data::default_provider(), first);
}

TEST(DefaultProviderTests, EveryFactoryCallTransfersAFreshAdaptor) {
    const auto byte_type = data::byte_string();
    const auto utf8_type = data::utf8_string();
    auto first_byte = data::default_provider().make_byte_string(byte_type);
    auto second_byte = data::default_provider().make_byte_string(byte_type);
    auto first_utf8 = data::default_provider().make_utf8_string(utf8_type);
    auto second_utf8 = data::default_provider().make_utf8_string(utf8_type);

    EXPECT_NE(first_byte.get(), second_byte.get());
    EXPECT_NE(first_utf8.get(), second_utf8.get());
    EXPECT_NE(first_byte, nullptr);
    EXPECT_NE(first_utf8, nullptr);
}

TEST(DefaultProviderTests, ByteStorageInitializesAndRoundTripsEveryMode) {
    struct Case {
        data::Storage::Mode mode;
        std::size_t configured;
        std::size_t initial_size;
    };
    const Case cases[] = {
        {data::Storage::Mode::FixedSize, 3, 3},
        {data::Storage::Mode::FixedCapacity, 3, 0},
        {data::Storage::Mode::InitialCapacity, 3, 0},
        {data::Storage::Mode::VariableSize, 0, 0},
    };

    for (const auto& test_case : cases) {
        const auto storage =
            test_case.mode == data::Storage::Mode::VariableSize
                ? data::Storage(test_case.mode)
                : data::Storage(test_case.mode, test_case.configured);
        const auto type =
            data::make_string(data::StringEncoding::Byte, storage);
        auto adaptor = data::default_provider().make_byte_string(type);
        EXPECT_EQ(adaptor->get(*type).size(), test_case.initial_size);
        adaptor->set(*type, std::string_view("A\0B\xff", 4));
        EXPECT_EQ(adaptor->get(*type), std::string_view("A\0B\xff", 4));
    }
}

TEST(DefaultProviderTests, Utf8StorageInitializesAndRoundTripsEveryMode) {
    struct Case {
        data::Storage::Mode mode;
        std::size_t configured;
    };
    const Case cases[] = {
        {data::Storage::Mode::FixedCapacity, 3},
        {data::Storage::Mode::InitialCapacity, 3},
        {data::Storage::Mode::VariableSize, 0},
    };
    const std::u8string_view expected(u8"A\0\u00e9\U0001F642", 8);

    for (const auto& test_case : cases) {
        const auto storage =
            test_case.mode == data::Storage::Mode::VariableSize
                ? data::Storage(test_case.mode)
                : data::Storage(test_case.mode, test_case.configured);
        const auto type =
            data::make_string(data::StringEncoding::Utf8, storage);
        auto adaptor = data::default_provider().make_utf8_string(type);
        EXPECT_TRUE(adaptor->get(*type).empty());
        adaptor->set(*type, expected);
        EXPECT_EQ(adaptor->get(*type), expected);
    }
}

TEST(DefaultProviderTests, IndependentStoresAndBorrowedViewsRemainStableUntilMutation) {
    const auto type = data::byte_string();
    auto first = data::default_provider().make_byte_string(type);
    auto second = data::default_provider().make_byte_string(type);
    first->set(*type, "first");
    second->set(*type, "second");

    const auto first_view = first->get(*type);
    const auto first_data = first_view.data();
    EXPECT_EQ(first_view, "first");
    EXPECT_EQ(first->get(*type).data(), first_data);
    second->set(*type, "changed");
    EXPECT_EQ(first_view, "first");
}

TEST(DefaultProviderTests, ConstructorsValidateTypeAndEncoding) {
    EXPECT_THROW(
        data::DefaultByteStringAdaptor{
            std::shared_ptr<const data::StringType>{}},
        std::invalid_argument);
    EXPECT_THROW(data::DefaultByteStringAdaptor{data::utf8_string()},
                 std::invalid_argument);
    EXPECT_THROW(
        data::DefaultUtf8StringAdaptor{
            std::shared_ptr<const data::StringType>{}},
        std::invalid_argument);
    EXPECT_THROW(data::DefaultUtf8StringAdaptor{data::byte_string()},
                 std::invalid_argument);
}

}  // namespace
