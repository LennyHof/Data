#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

import data.int_accessor;
import data.int_adaptor;
import data.integer_type;
import data.accessor_id;

namespace {

class IntProvider final : public data::IntAdaptor {
public:
    explicit IntProvider(std::int64_t initial) : value(initial) {}

    void set(const data::IntegerType& associated, std::int64_t next) override {
        ++set_calls;
        set_type = &associated;
        if (throw_on_set) {
            throw failure;
        }
        value = next;
    }

    auto get(const data::IntegerType& associated) const -> std::int64_t override {
        ++get_calls;
        get_type = &associated;
        if (throw_on_get) {
            throw failure;
        }
        return value;
    }

    std::int64_t value;
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::IntegerType* get_type = nullptr;
    const data::IntegerType* set_type = nullptr;
    bool throw_on_get = false;
    bool throw_on_set = false;
    std::runtime_error failure{"provider failure"};
};

TEST(IntAccessorTests, EmbeddedValuesSupportUpdatesAndComparisons) {
    data::Int value(-7);
    EXPECT_EQ(value.get(), -7);
    value.set(42);
    EXPECT_EQ(value.get(), 42);
    EXPECT_EQ(data::Int(42), value);
    EXPECT_LT(data::Int(-1), data::Int(0));
}

TEST(IntAccessorTests, EmbeddedRangeUsesSigned64Limits) {
    data::Int value(std::int64_t{127});
    value.set(std::numeric_limits<std::int64_t>::min());
    value.set(std::numeric_limits<std::int64_t>::max());
    EXPECT_EQ(value.get(), std::numeric_limits<std::int64_t>::max());
}

TEST(IntAccessorTests, EmbeddedComparisonsMatchAllRepresentedValues) {
    data::Int lower(-2);
    data::Int same(-2);
    data::Int higher(3);

    EXPECT_TRUE(lower == same);
    EXPECT_TRUE(lower != higher);
    EXPECT_TRUE(lower < higher);
    EXPECT_TRUE(lower <= same);
    EXPECT_TRUE(higher > lower);
    EXPECT_TRUE(higher >= same);
    EXPECT_FALSE(lower == higher);
    EXPECT_FALSE(higher <= lower);
}

TEST(IntAccessorTests, EverySignedStorageWidthAcceptsBothBounds) {
    struct Case {
        std::shared_ptr<const data::IntegerType> type;
        std::int64_t minimum;
        std::int64_t maximum;
    };
    const Case cases[] = {
        {data::int8(), -128, 127},
        {data::int16(), -32768, 32767},
        {data::int32(), -2147483648LL, 2147483647LL},
        {data::int64(), std::numeric_limits<std::int64_t>::min(),
         std::numeric_limits<std::int64_t>::max()},
    };

    for (const auto& test_case : cases) {
        auto provider = std::make_unique<IntProvider>(test_case.minimum);
        auto* raw = provider.get();
        data::Int value(std::move(provider), test_case.type);
        EXPECT_EQ(value.get(), test_case.minimum);
        value.set(test_case.minimum);
        value.set(test_case.maximum);
        EXPECT_EQ(raw->value, test_case.maximum);
        EXPECT_EQ(raw->set_calls, 2);
    }
}

TEST(IntAccessorTests, EveryNarrowStorageRejectsOutsideBothBounds) {
    struct Case {
        std::shared_ptr<const data::IntegerType> type;
        std::int64_t minimum;
        std::int64_t maximum;
        const char* lower_message;
        const char* upper_message;
    };
    const Case cases[] = {
        {data::int8(), -128, 127,
         "Value -129 is out of 8 bits storage range of -128 to 127.",
         "Value 128 is out of 8 bits storage range of -128 to 127."},
        {data::int16(), -32768, 32767,
         "Value -32769 is out of 16 bits storage range of -32768 to 32767.",
         "Value 32768 is out of 16 bits storage range of -32768 to 32767."},
        {data::int32(), -2147483648LL, 2147483647LL,
         "Value -2147483649 is out of 32 bits storage range of -2147483648 to 2147483647.",
         "Value 2147483648 is out of 32 bits storage range of -2147483648 to 2147483647."},
    };

    for (const auto& test_case : cases) {
        auto provider = std::make_unique<IntProvider>(test_case.minimum);
        auto* raw = provider.get();
        data::Int value(std::move(provider), test_case.type);
        try {
            value.set(test_case.minimum - 1);
            FAIL() << "Expected lower-bound rejection";
        } catch (const std::invalid_argument& error) {
            EXPECT_STREQ(error.what(), test_case.lower_message);
        }
        EXPECT_EQ(raw->value, test_case.minimum);
        try {
            value.set(test_case.maximum + 1);
            FAIL() << "Expected upper-bound rejection";
        } catch (const std::invalid_argument& error) {
            EXPECT_STREQ(error.what(), test_case.upper_message);
        }
        EXPECT_EQ(raw->value, test_case.minimum);
        EXPECT_EQ(raw->set_calls, 0);
    }
}

TEST(IntAccessorTests, NarrowProviderRejectsOutOfRangeWithoutCallingProvider) {
    auto provider = std::make_unique<IntProvider>(127);
    auto* raw = provider.get();
    data::Int value(std::move(provider), data::int8());

    EXPECT_THROW(
        {
            try {
                value.set(128);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Value 128 is out of 8 bits storage range of -128 to 127.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(IntAccessorTests, ProviderConstructorValidatesInOrder) {
    try {
        data::Int(std::make_unique<IntProvider>(0), nullptr);
        FAIL() << "Expected null type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be access level.");
    }
    try {
        data::Int(std::make_unique<IntProvider>(0), data::integer());
        FAIL() << "Expected compare-level type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be access level.");
    }
    try {
        data::Int(std::unique_ptr<data::IntAdaptor>{}, data::uint8());
        FAIL() << "Expected signedness rejection before null adaptor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be signed.");
    }
    try {
        data::Int(std::unique_ptr<data::IntAdaptor>{}, data::int8());
        FAIL() << "Expected null adaptor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Adaptor must not be null.");
    }
}

TEST(IntAccessorTests, TypeDirectedConstructionRetainsExactTypeAtZero) {
    const std::shared_ptr<const data::IntegerType> types[] = {
        data::int8(), data::int16(), data::int32(), data::int64(),
    };
    for (const auto& type : types) {
        data::Int value(type);
        EXPECT_EQ(value.integer_type(), type);
        EXPECT_EQ(value.data_type(), type);
        EXPECT_EQ(value.get(), 0);
    }
    EXPECT_EQ(data::Int::kAccessorId, data::AccessorId::Int);
}

TEST(IntAccessorTests, TypeDirectedConstructionValidatesTypeThenSignedness) {
    EXPECT_THROW(
        {
            try {
                data::Int value(std::shared_ptr<const data::IntegerType>{});
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::Int value(data::integer());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::Int value(data::uint8());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be signed.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(IntAccessorTests, ProviderReceivesExactTypeAndEachOperationDelegatesOnce) {
    const auto type = data::int16();
    auto provider = std::make_unique<IntProvider>(12);
    auto* raw = provider.get();
    data::Int value(std::move(provider), type);

    EXPECT_EQ(value.get(), 12);
    value.set(-20);
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->get_type, type.get());
    EXPECT_EQ(raw->set_type, type.get());
}

TEST(IntAccessorTests, ReadOnlyAndProviderFailuresPropagateWithoutLocalCalls) {
    auto provider = std::make_unique<IntProvider>(4);
    auto* raw = provider.get();
    raw->throw_on_get = true;
    data::Int value(std::move(provider), data::int8());

    EXPECT_THROW(static_cast<void>(value.get()), std::runtime_error);
    value.set_read_only();
    EXPECT_THROW(value.set(5), std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(IntAccessorTests, ProviderUpdateFailurePropagatesUnchanged) {
    auto provider = std::make_unique<IntProvider>(4);
    auto* raw = provider.get();
    raw->throw_on_set = true;
    data::Int value(std::move(provider), data::int8());

    try {
        value.set(5);
        FAIL() << "Expected provider update failure";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "provider failure");
    }
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->set_type, data::int8().get());
}

TEST(IntAccessorTests, CopySnapshotsAndAssignmentPreservesDestinationMode) {
    auto provider = std::make_unique<IntProvider>(9);
    auto* raw = provider.get();
    data::Int source(std::move(provider), data::int8());
    data::Int copy(source);
    raw->value = 10;

    EXPECT_EQ(copy.get(), 9);
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_FALSE(copy.is_read_only());

    data::Int embedded(1);
    embedded = source;
    EXPECT_EQ(embedded.get(), 10);
    EXPECT_EQ(embedded.integer_type(), data::int64());

    data::Int destination(std::make_unique<IntProvider>(0), data::int16());
    destination = copy;
    EXPECT_EQ(destination.get(), 9);
    EXPECT_EQ(destination.integer_type(), data::int16());
}

TEST(IntAccessorTests, ReadOnlyAssignmentRejectsBeforeReadingSource) {
    auto source_provider = std::make_unique<IntProvider>(9);
    auto* source_raw = source_provider.get();
    data::Int source(std::move(source_provider), data::int8());
    data::Int destination(1);
    destination.set_read_only();

    EXPECT_THROW(destination = source, std::invalid_argument);
    EXPECT_EQ(source_raw->get_calls, 0);
}

TEST(IntAccessorTests, MoveTransfersProviderAndReadOnlyState) {
    auto provider = std::make_unique<IntProvider>(8);
    data::Int source(std::move(provider), data::int8());
    source.set_read_only();
    data::Int moved(std::move(source));
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_EQ(moved.get(), 8);
}

TEST(IntAccessorTests, OwnershipMatrixCoversEmbeddedProviderAndSelfAssignment) {
    data::Int embedded_source(5);
    embedded_source.set_read_only();
    data::Int embedded_copy(embedded_source);
    EXPECT_FALSE(embedded_copy.is_read_only());
    EXPECT_EQ(embedded_copy.get(), 5);

    data::Int embedded_moved(std::move(embedded_source));
    EXPECT_TRUE(embedded_moved.is_read_only());
    EXPECT_EQ(embedded_moved.get(), 5);

    auto provider = std::make_unique<IntProvider>(9);
    auto* raw = provider.get();
    data::Int source(std::move(provider), data::int8());
    source = source;
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->value, 9);

    data::Int embedded_destination(1);
    embedded_destination = source;
    EXPECT_EQ(embedded_destination.get(), 9);
    EXPECT_EQ(embedded_destination.integer_type(), data::int64());

    auto destination_provider = std::make_unique<IntProvider>(0);
    auto* destination_raw = destination_provider.get();
    data::Int provider_destination(std::move(destination_provider), data::int16());
    provider_destination = embedded_destination;
    EXPECT_EQ(destination_raw->value, 9);
    EXPECT_EQ(provider_destination.integer_type(), data::int16());
}

}  // namespace
