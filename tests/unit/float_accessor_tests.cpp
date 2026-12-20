#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

import data.float_accessor;
import data.float_adaptor;
import data.float_type;
import data.accessor_id;

namespace {

class FloatProvider final : public data::FloatAdaptor {
public:
    explicit FloatProvider(double initial) : value(initial) {}

    void set(const data::FloatType& associated, double next) override {
        ++set_calls;
        set_type = &associated;
        if (throw_on_set) {
            throw failure;
        }
        value = next;
    }

    auto get(const data::FloatType& associated) const -> double override {
        ++get_calls;
        get_type = &associated;
        if (throw_on_get) {
            throw failure;
        }
        return value;
    }

    double value;
    mutable int get_calls = 0;
    int set_calls = 0;
    mutable const data::FloatType* get_type = nullptr;
    const data::FloatType* set_type = nullptr;
    bool throw_on_get = false;
    bool throw_on_set = false;
    std::runtime_error failure{"provider failure"};
};

TEST(FloatAccessorTests, EmbeddedValuesSupportUpdatesAndComparisons) {
    data::Float value(-7.5);
    value.set(42.25);
    EXPECT_DOUBLE_EQ(value.get(), 42.25);
    EXPECT_EQ(data::Float(42.25), value);
    EXPECT_LT(data::Float(-1.0), data::Float(0.0));
}

TEST(FloatAccessorTests, EmbeddedComparisonsMatchAllRepresentedValues) {
    data::Float lower(-2.5);
    data::Float same(-2.5);
    data::Float higher(3.25);

    EXPECT_TRUE(lower == same);
    EXPECT_TRUE(lower != higher);
    EXPECT_TRUE(lower < higher);
    EXPECT_TRUE(lower <= same);
    EXPECT_TRUE(higher > lower);
    EXPECT_TRUE(higher >= same);
    EXPECT_FALSE(lower == higher);
    EXPECT_FALSE(higher <= lower);
}

TEST(FloatAccessorTests, EveryFloatStorageAcceptsFiniteBoundsAndRejectsOutsideValues) {
    struct Case {
        std::shared_ptr<const data::FloatType> type;
        double limit;
        const char* lower_message;
        const char* upper_message;
    };
    const Case cases[] = {
        {data::float32(), static_cast<double>(std::numeric_limits<float>::max()),
         "Value -6.8056469327705772e+38 is out of 32 bits storage range of "
         "-3.4028234663852886e+38 to 3.4028234663852886e+38.",
         "Value 6.8056469327705772e+38 is out of 32 bits storage range of "
         "-3.4028234663852886e+38 to 3.4028234663852886e+38."},
        {data::float64(), std::numeric_limits<double>::max(), nullptr, nullptr},
    };

    for (const auto& test_case : cases) {
        auto provider = std::make_unique<FloatProvider>(0.0);
        auto* raw = provider.get();
        data::Float value(std::move(provider), test_case.type);
        value.set(-test_case.limit);
        value.set(test_case.limit);
        EXPECT_DOUBLE_EQ(raw->value, test_case.limit);
        EXPECT_EQ(raw->set_calls, 2);

        if (test_case.lower_message != nullptr) {
            try {
                value.set(-2.0 * test_case.limit);
                FAIL() << "Expected lower-bound rejection";
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), test_case.lower_message);
            }
            try {
                value.set(2.0 * test_case.limit);
                FAIL() << "Expected upper-bound rejection";
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), test_case.upper_message);
            }
            EXPECT_DOUBLE_EQ(raw->value, test_case.limit);
            EXPECT_EQ(raw->set_calls, 2);
        }
    }
}

TEST(FloatAccessorTests, RejectsNaNInfinityAndNarrowRange) {
    data::Float direct(1.0);
    EXPECT_THROW(direct.set(std::numeric_limits<double>::quiet_NaN()),
                 std::invalid_argument);
    EXPECT_THROW(direct.set(std::numeric_limits<double>::infinity()),
                 std::invalid_argument);
    EXPECT_DOUBLE_EQ(direct.get(), 1.0);

    auto provider = std::make_unique<FloatProvider>(0.0);
    auto* raw = provider.get();
    data::Float narrow(std::move(provider), data::float32());
    EXPECT_THROW(narrow.set(std::numeric_limits<double>::max()),
                 std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(FloatAccessorTests, RejectsBothInfinitiesAndNaNWithoutChangingOrDelegating) {
    auto provider = std::make_unique<FloatProvider>(1.25);
    auto* raw = provider.get();
    data::Float value(std::move(provider), data::float64());
    const double invalid_values[] = {
        std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::infinity(),
        -std::numeric_limits<double>::infinity(),
    };

    for (const auto invalid : invalid_values) {
        EXPECT_THROW(value.set(invalid), std::invalid_argument);
        EXPECT_DOUBLE_EQ(raw->value, 1.25);
    }
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(FloatAccessorTests, ProviderConstructorValidatesTypeAndAdaptor) {
    try {
        data::Float(std::make_unique<FloatProvider>(0.0), nullptr);
        FAIL() << "Expected null type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Float type must be access level.");
    }
    try {
        data::Float(std::make_unique<FloatProvider>(0.0), data::floating());
        FAIL() << "Expected compare-level type rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Float type must be access level.");
    }
    try {
        data::Float(std::unique_ptr<data::FloatAdaptor>{}, data::float64());
        FAIL() << "Expected null adaptor rejection";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Adaptor must not be null.");
    }
}

TEST(FloatAccessorTests, TypeDirectedConstructionRetainsExactTypeAtZero) {
    const std::shared_ptr<const data::FloatType> types[] = {
        data::float32(), data::float64(),
    };
    for (const auto& type : types) {
        data::Float value(type);
        EXPECT_EQ(value.float_type(), type);
        EXPECT_EQ(value.data_type(), type);
        EXPECT_DOUBLE_EQ(value.get(), 0.0);
    }
    EXPECT_EQ(data::Float::kAccessorId, data::AccessorId::Float);
}

TEST(FloatAccessorTests, TypeDirectedConstructionRejectsInvalidType) {
    EXPECT_THROW(
        {
            try {
                data::Float value(std::shared_ptr<const data::FloatType>{});
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Float type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                data::Float value(data::floating());
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Float type must be access level.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(FloatAccessorTests, ProviderReceivesExactTypeAndDelegates) {
    const auto type = data::float32();
    auto provider = std::make_unique<FloatProvider>(1.5F);
    auto* raw = provider.get();
    data::Float value(std::move(provider), type);
    EXPECT_DOUBLE_EQ(value.get(), 1.5);
    value.set(2.5);
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->get_type, type.get());
    EXPECT_EQ(raw->set_type, type.get());
}

TEST(FloatAccessorTests, ProviderFailuresPropagateAndReadOnlyPreventsUpdates) {
    auto provider = std::make_unique<FloatProvider>(4.0);
    auto* raw = provider.get();
    raw->throw_on_get = true;
    data::Float value(std::move(provider), data::float64());
    EXPECT_THROW(static_cast<void>(value.get()), std::runtime_error);
    value.set_read_only();
    EXPECT_THROW(value.set(5.0), std::invalid_argument);
    EXPECT_EQ(raw->set_calls, 0);
}

TEST(FloatAccessorTests, ProviderUpdateFailurePropagatesUnchanged) {
    auto provider = std::make_unique<FloatProvider>(4.0);
    auto* raw = provider.get();
    raw->throw_on_set = true;
    data::Float value(std::move(provider), data::float64());

    try {
        value.set(5.0);
        FAIL() << "Expected provider update failure";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "provider failure");
    }
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_EQ(raw->set_type, data::float64().get());
}

TEST(FloatAccessorTests, CopySnapshotsAndAssignmentPreservesDestinationMode) {
    auto provider = std::make_unique<FloatProvider>(9.5);
    auto* raw = provider.get();
    data::Float source(std::move(provider), data::float32());
    data::Float copy(source);
    raw->value = 10.5;
    EXPECT_DOUBLE_EQ(copy.get(), 9.5);
    EXPECT_FALSE(copy.is_read_only());

    data::Float destination(std::make_unique<FloatProvider>(0.0), data::float32());
    destination = copy;
    EXPECT_DOUBLE_EQ(destination.get(), 9.5);
    EXPECT_EQ(destination.float_type(), data::float32());

    source.set_read_only();
    data::Float moved(std::move(source));
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_DOUBLE_EQ(moved.get(), 10.5);
}

TEST(FloatAccessorTests, NaNComparisonsAreUnordered) {
    auto provider = std::make_unique<FloatProvider>(
        std::numeric_limits<double>::quiet_NaN());
    data::Float value(std::move(provider), data::float64());
    EXPECT_TRUE((value <=> data::Float(1.0)) == std::partial_ordering::unordered);
}

TEST(FloatAccessorTests, OwnershipMatrixCoversEmbeddedProviderAndSelfAssignment) {
    data::Float embedded_source(5.5);
    embedded_source.set_read_only();
    data::Float embedded_copy(embedded_source);
    EXPECT_FALSE(embedded_copy.is_read_only());
    EXPECT_DOUBLE_EQ(embedded_copy.get(), 5.5);

    data::Float embedded_moved(std::move(embedded_source));
    EXPECT_TRUE(embedded_moved.is_read_only());
    EXPECT_DOUBLE_EQ(embedded_moved.get(), 5.5);

    auto provider = std::make_unique<FloatProvider>(9.5);
    auto* raw = provider.get();
    data::Float source(std::move(provider), data::float64());
    source = source;
    EXPECT_EQ(raw->get_calls, 1);
    EXPECT_EQ(raw->set_calls, 1);
    EXPECT_DOUBLE_EQ(raw->value, 9.5);

    data::Float embedded_destination(1.0);
    embedded_destination = source;
    EXPECT_DOUBLE_EQ(embedded_destination.get(), 9.5);
    EXPECT_EQ(embedded_destination.float_type(), data::float64());

    auto destination_provider = std::make_unique<FloatProvider>(0.0);
    auto* destination_raw = destination_provider.get();
    data::Float provider_destination(std::move(destination_provider), data::float32());
    provider_destination = embedded_destination;
    EXPECT_DOUBLE_EQ(destination_raw->value, 9.5);
    EXPECT_EQ(provider_destination.float_type(), data::float32());
}

TEST(FloatAccessorTests, ReadOnlyAssignmentRejectsBeforeReadingSource) {
    auto provider = std::make_unique<FloatProvider>(9.5);
    auto* raw = provider.get();
    data::Float source(std::move(provider), data::float32());
    data::Float destination(1.0);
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
