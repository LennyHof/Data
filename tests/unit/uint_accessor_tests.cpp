#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

import data.uint_accessor;
import data.uint_adaptor;
import data.integer_type;
import data.accessor_id;

namespace {

class UIntProvider final : public data::UIntAdaptor {
public:
    explicit UIntProvider(std::uint64_t initial) : value(initial) {}

    void set(const data::IntegerType& associated, std::uint64_t next) override {
        ++set_calls;
        set_type = &associated;
        if (throw_on_set) {
            throw failure;
        }
        value = next;
    }

    auto get(const data::IntegerType& associated) const -> std::uint64_t override {
        ++get_calls;
        get_type = &associated;
        if (throw_on_get) {
            throw failure;
        }
        return value;
    }

    std::uint64_t value;
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::IntegerType* get_type = nullptr;
    const data::IntegerType* set_type = nullptr;
    bool throw_on_get = false;
    bool throw_on_set = false;
    std::runtime_error failure{"provider failure"};
};

TEST(UIntAccessorTests, EmbeddedValuesSupportUpdatesAndComparisons) {
    data::UInt value(7);
    value.set(42);
    EXPECT_EQ(value.get(), 42);
    EXPECT_EQ(data::UInt(42), value);
    EXPECT_LT(data::UInt(1), data::UInt(2));
}

TEST(UIntAccessorTests, EmbeddedRangeUsesUnsigned64Limits) {
    data::UInt value(0);
    value.set(std::numeric_limits<std::uint64_t>::max());
    EXPECT_EQ(value.get(), std::numeric_limits<std::uint64_t>::max());
}

TEST(UIntAccessorTests, EmbeddedComparisonsMatchAllRepresentedValues) {
    data::UInt lower(2);
    data::UInt same(2);
    data::UInt higher(3);

    EXPECT_TRUE(lower == same);
    EXPECT_TRUE(lower != higher);
    EXPECT_TRUE(lower < higher);
    EXPECT_TRUE(lower <= same);
    EXPECT_TRUE(higher > lower);
    EXPECT_TRUE(higher >= same);
    EXPECT_FALSE(lower == higher);
    EXPECT_FALSE(higher <= lower);
}

TEST(UIntAccessorTests, EveryUnsignedStorageWidthAcceptsBothBounds) {
    struct Case {
        std::shared_ptr<const data::IntegerType> type;
        std::uint64_t maximum;
    };
    const Case cases[] = {
        {data::uint8(), 255},
        {data::uint16(), 65535},
        {data::uint32(), 4294967295ULL},
        {data::uint64(), std::numeric_limits<std::uint64_t>::max()},
    };

    for (const auto& test_case : cases) {
        auto provider = std::make_unique<UIntProvider>(0);
        auto* raw = provider.get();
        data::UInt value(std::move(provider), test_case.type);
        value.set(0);
        value.set(test_case.maximum);
        EXPECT_EQ(raw->value, test_case.maximum);
        EXPECT_EQ(raw->set_calls, 2);
    }
}

TEST(UIntAccessorTests, EveryNarrowStorageRejectsAboveItsMaximum) {
    struct Case {
        std::shared_ptr<const data::IntegerType> type;
        std::uint64_t maximum;
        const char* message;
    };
    const Case cases[] = {
        {data::uint8(), 255,
         "Value 256 is out of 8 bits storage range of 0 to 255."},
        {data::uint16(), 65535,
         "Value 65536 is out of 16 bits storage range of 0 to 65535."},
        {data::uint32(), 4294967295ULL,
         "Value 4294967296 is out of 32 bits storage range of 0 to 4294967295."},
    };

    for (const auto& test_case : cases) {
        auto provider = std::make_unique<UIntProvider>(test_case.maximum);
        auto* raw = provider.get();
        data::UInt value(std::move(provider), test_case.type);
        try {
            value.set(test_case.maximum + 1);
            FAIL() << "Expected upper-bound rejection";
        } catch (const std::invalid_argument& error) {
            EXPECT_STREQ(error.what(), test_case.message);
        }
        EXPECT_EQ(raw->value, test_case.maximum);
        EXPECT_EQ(raw->set_calls, 0);
    }
}

TEST(UIntAccessorTests, NarrowProviderRejectsOutOfRangeWithoutCallingProvider) {
    auto provider = std::make_unique<UIntProvider>(255);
    auto* raw = provider.get();
    data::UInt value(std::move(provider), data::uint8());

    EXPECT_THROW(
        {
            try {
                value.set(256);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Value 256 is out of 8 bits storage range of 0 to 255.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(UIntAccessorTests, ProviderConstructorValidatesInOrder) {
    try {
        data::UInt(std::make_unique<UIntProvider>(0), nullptr);
        FAIL() << "Expected null type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be access level.");
    }
    try {
        data::UInt(std::make_unique<UIntProvider>(0), data::integer());
        FAIL() << "Expected compare-level type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be access level.");
    }
    try {
        data::UInt(std::unique_ptr<data::UIntAdaptor>{}, data::int8());
        FAIL() << "Expected signedness rejection before null adaptor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Integer type must be unsigned.");
    }
    try {
        data::UInt(std::unique_ptr<data::UIntAdaptor>{}, data::uint8());
        FAIL() << "Expected null adaptor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Adaptor must not be null.");
    }
}

TEST(UIntAccessorTests, TypeDirectedConstructionRetainsExactTypeAtZero) {
    const std::shared_ptr<const data::IntegerType> types[] = {
        data::uint8(), data::uint16(), data::uint32(), data::uint64(),
    };
    for (const auto& type : types) {
        data::UInt value(type);
        EXPECT_EQ(value.integer_type(), type);
        EXPECT_EQ(value.data_type(), type);
        EXPECT_EQ(value.get(), 0);
    }
    EXPECT_EQ(data::UInt::kAccessorId, data::AccessorId::UInt);
}

TEST(UIntAccessorTests, TypeDirectedConstructionValidatesTypeThenSignedness) {
    EXPECT_THROW(
        {
            try {
                data::UInt value(std::shared_ptr<const data::IntegerType>{});
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::UInt value(data::integer());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::UInt value(data::int8());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Integer type must be unsigned.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(UIntAccessorTests, ProviderReceivesExactTypeAndDelegates) {
    const auto type = data::uint16();
    auto provider = std::make_unique<UIntProvider>(12);
    auto* raw = provider.get();
    data::UInt value(std::move(provider), type);
    EXPECT_EQ(value.get(), 12);
    value.set(20);
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->get_type, type.get());
    EXPECT_EQ(raw->set_type, type.get());
}

TEST(UIntAccessorTests, ProviderFailuresPropagateAndReadOnlyPreventsUpdates) {
    auto provider = std::make_unique<UIntProvider>(4);
    auto* raw = provider.get();
    raw->throw_on_get = true;
    data::UInt value(std::move(provider), data::uint8());
    EXPECT_THROW(static_cast<void>(value.get()), std::runtime_error);
    value.set_read_only();
    EXPECT_THROW(value.set(5), std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(UIntAccessorTests, ProviderUpdateFailurePropagatesUnchanged) {
    auto provider = std::make_unique<UIntProvider>(4);
    auto* raw = provider.get();
    raw->throw_on_set = true;
    data::UInt value(std::move(provider), data::uint8());

    try {
        value.set(5);
        FAIL() << "Expected provider update failure";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "provider failure");
    }
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->set_type, data::uint8().get());
}

TEST(UIntAccessorTests, CopyAndMovePreserveRequiredOwnershipSemantics) {
    auto provider = std::make_unique<UIntProvider>(9);
    auto* raw = provider.get();
    data::UInt source(std::move(provider), data::uint8());
    data::UInt copy(source);
    raw->value = 10;
    EXPECT_EQ(copy.get(), 9);
    EXPECT_FALSE(copy.is_read_only());

    data::UInt destination(std::make_unique<UIntProvider>(0), data::uint16());
    destination = copy;
    EXPECT_EQ(destination.get(), 9);
    EXPECT_EQ(destination.integer_type(), data::uint16());

    source.set_read_only();
    data::UInt moved(std::move(source));
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_EQ(moved.get(), 10);
}

TEST(UIntAccessorTests, OwnershipMatrixCoversEmbeddedProviderAndSelfAssignment) {
    data::UInt embedded_source(5);
    embedded_source.set_read_only();
    data::UInt embedded_copy(embedded_source);
    EXPECT_FALSE(embedded_copy.is_read_only());
    EXPECT_EQ(embedded_copy.get(), 5);

    data::UInt embedded_moved(std::move(embedded_source));
    EXPECT_TRUE(embedded_moved.is_read_only());
    EXPECT_EQ(embedded_moved.get(), 5);

    auto provider = std::make_unique<UIntProvider>(9);
    auto* raw = provider.get();
    data::UInt source(std::move(provider), data::uint8());
    source = source;
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->value, 9);

    data::UInt embedded_destination(1);
    embedded_destination = source;
    EXPECT_EQ(embedded_destination.get(), 9);
    EXPECT_EQ(embedded_destination.integer_type(), data::uint64());

    auto destination_provider = std::make_unique<UIntProvider>(0);
    auto* destination_raw = destination_provider.get();
    data::UInt provider_destination(std::move(destination_provider), data::uint16());
    provider_destination = embedded_destination;
    EXPECT_EQ(destination_raw->value, 9);
    EXPECT_EQ(provider_destination.integer_type(), data::uint16());
}

TEST(UIntAccessorTests, ReadOnlyAssignmentRejectsBeforeReadingSource) {
    auto provider = std::make_unique<UIntProvider>(9);
    auto* raw = provider.get();
    data::UInt source(std::move(provider), data::uint8());
    data::UInt destination(1);
    destination.set_read_only();

    try {
        destination = source;
        FAIL() << "Expected read-only assignment rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Unable to update a read-only value.");
    }
    EXPECT_EQ(raw->get_calls, 0);
    EXPECT_EQ(raw->set_calls, 0);
}

}  // namespace
