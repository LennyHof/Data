#include <gtest/gtest.h>

#include <atomic>
#include <string>
#include <thread>
#include <vector>

import data.type;
import data.storage;
import data.boolean_type;
import data.integer_type;
import data.list_type;
import data.numeric_category;

namespace {

void expect_concurrent_description(const std::shared_ptr<const data::Type>& type,
                                    const std::string& expected) {
    constexpr int kThreadCount = 16;
    std::atomic<bool> start{false};
    std::vector<std::thread> threads;
    std::vector<std::string> results(kThreadCount);

    for (int index = 0; index < kThreadCount; ++index) {
        threads.emplace_back([&, index] {
            while (!start.load()) {
                std::this_thread::yield();
            }
            results[index] = type->describe();
        });
    }
    start = true;
    for (auto& thread : threads) {
        thread.join();
    }
    for (const auto& result : results) {
        EXPECT_EQ(result, expected);
    }
}

TEST(DescriptionCacheTests, RepeatedAndConcurrentPrimitiveDescriptionIsStable) {
    const auto type = data::make_integer(
        data::IntegerEncoding::Signed, data::IntegerStorage::B32);
    const auto expected = type->describe();
    EXPECT_EQ(type->describe(), expected);
    expect_concurrent_description(type, expected);
}

TEST(DescriptionCacheTests, RepeatedAndConcurrentCompositeDescriptionIsStable) {
    const auto type = data::make_list(
        data::int32(), data::Storage(data::Storage::Mode::VariableSize));
    const auto expected = type->describe();
    EXPECT_EQ(type->describe(), expected);
    expect_concurrent_description(type, expected);
}

TEST(DescriptionCacheTests, RepeatedAndConcurrentCategoryDescriptionIsStable) {
    const std::shared_ptr<const data::Type> type = data::make_numeric();
    const auto expected = type->describe();
    EXPECT_EQ(type->describe(), expected);
    expect_concurrent_description(type, expected);
}

}  // namespace
