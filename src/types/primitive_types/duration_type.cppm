module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

export module data.duration_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/// Duration unit group property values.
export enum class DurationUnitGroup { YearToMonth, DayToSecond };

/**
 * @brief Duration resolution property values, from coarsest to finest.
 *
 * The enumerator order encodes the coarse-to-fine order, so "equal to or
 * finer than" is an underlying-value comparison.
 */
export enum class DurationResolution {
    Year,
    Month,
    Day,
    Hour,
    Minute,
    Second,
    Millisecond,
    Microsecond,
    Nanosecond
};

/**
 * @brief Return the display name for a duration unit group.
 * @param group The unit group.
 * @return The name, for example "Year To Month".
 */
export [[nodiscard]] auto unit_group_name(DurationUnitGroup group) -> std::string_view;

/**
 * @brief Return the display name for a duration resolution.
 * @param resolution The resolution.
 * @return The name, for example "Second".
 */
export [[nodiscard]] auto resolution_name(DurationResolution resolution) -> std::string_view;

/**
 * @brief Duration data type with optional unit group and resolution.
 */
export class DurationType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Duration;

    /**
     * @brief Create a duration data type.
     * @param group Optional year-to-month or day-to-second unit group.
     * @param resolution Optional resolution; requires a group and must belong
     *        to it.
     * @throws std::invalid_argument For each invalid definition, with the
     *         mandated diagnostic.
     */
    explicit DurationType(std::optional<DurationUnitGroup> group = {},
                          std::optional<DurationResolution> resolution = {});

    /// Return the optional unit group.
    [[nodiscard]] auto unit_group() const -> std::optional<DurationUnitGroup> { return group_; }

    /// Return the optional resolution.
    [[nodiscard]] auto resolution() const -> std::optional<DurationResolution> {
        return resolution_;
    }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::optional<DurationUnitGroup> group_;
    std::optional<DurationResolution> resolution_;
};

/**
 * @brief Create a Duration type.
 * @param group Optional year-to-month or day-to-second unit group.
 * @param resolution Optional resolution; requires a group and must belong to it.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For each invalid definition, with the
 *         mandated diagnostic.
 */
export [[nodiscard]] auto make_duration(std::optional<DurationUnitGroup> group = {},
                                        std::optional<DurationResolution> resolution = {})
    -> std::shared_ptr<const DurationType>;

/// Predefined unconstrained Duration.
export [[nodiscard]] auto duration() -> std::shared_ptr<const DurationType>;

/// Predefined year-to-month Duration with no resolution.
export [[nodiscard]] auto year_to_month_duration() -> std::shared_ptr<const DurationType>;

/// Predefined day-to-second Duration with no resolution.
export [[nodiscard]] auto day_to_second_duration() -> std::shared_ptr<const DurationType>;

}  // namespace data
