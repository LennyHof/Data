module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.duration_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

auto unit_group_name(DurationUnitGroup group) -> std::string_view {
    return group == DurationUnitGroup::YearToMonth ? "Year To Month" : "Day To Second";
}

auto resolution_name(DurationResolution resolution) -> std::string_view {
    switch (resolution) {
        case DurationResolution::Year: return "Year";
        case DurationResolution::Month: return "Month";
        case DurationResolution::Day: return "Day";
        case DurationResolution::Hour: return "Hour";
        case DurationResolution::Minute: return "Minute";
        case DurationResolution::Second: return "Second";
        case DurationResolution::Millisecond: return "Millisecond";
        case DurationResolution::Microsecond: return "Microsecond";
        case DurationResolution::Nanosecond: return "Nanosecond";
    }
    return "Unknown";
}

namespace {

// Reject each invalid definition with its exact mandated diagnostic (FR-011).
// Year-to-month admits Year and Month; day-to-second admits Day..Nanosecond.
void validate(const std::optional<DurationUnitGroup>& group,
              const std::optional<DurationResolution>& resolution) {
    if (!resolution.has_value()) {
        return;
    }
    if (!group.has_value()) {
        detail::throw_invalid_definition(detail::kResolutionWithoutUnitGroup);
    }
    const bool year_to_month_resolution = *resolution <= DurationResolution::Month;
    if (*group == DurationUnitGroup::YearToMonth && !year_to_month_resolution) {
        detail::throw_invalid_definition(detail::substitute(detail::kResolutionNotYearToMonth,
                                                            resolution_name(*resolution)));
    }
    if (*group == DurationUnitGroup::DayToSecond && year_to_month_resolution) {
        detail::throw_invalid_definition(detail::substitute(detail::kResolutionNotDayToSecond,
                                                            resolution_name(*resolution)));
    }
}

}  // namespace

// Access requires a unit group; Duration values are comparable (FR-012, FR-004).
DurationType::DurationType(std::optional<DurationUnitGroup> group,
                           std::optional<DurationResolution> resolution)
    : PrimitiveType(kTypeId,
                    group.has_value() ? TypeLevel::Access : TypeLevel::Compare,
                    /*values_comparable=*/true,
                    group.has_value()
                        ? std::optional{group == DurationUnitGroup::YearToMonth
                                            ? AccessorId::YearToMonthDuration
                                            : AccessorId::DayToSecondDuration}
                        : std::nullopt),
      group_(group),
      resolution_(resolution) {
    validate(group_, resolution_);
}

// Provided-versus-required rules for Duration (FR-012): a requirement without
// a group accepts any Duration; groups must match; a required resolution must
// be present in the provided type and be equal to or finer than the required
// resolution.
auto DurationType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_duration = dynamic_cast<const DurationType*>(&provided);
    if (provided_duration == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (!group_.has_value()) {
        return detail::compatible_result();
    }
    if (!provided_duration->group_.has_value()) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required unit group is not specified in the provided type");
    }
    if (*provided_duration->group_ != *group_) {
        return detail::incompatible_result(provided.describe(), describe(),
                                           "the unit groups do not match");
    }
    if (!resolution_.has_value()) {
        return detail::compatible_result();
    }
    if (!provided_duration->resolution_.has_value()) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required resolution is not specified in the provided type");
    }
    // Finer resolutions have larger underlying values (FR-012).
    if (*provided_duration->resolution_ < *resolution_) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided resolution is coarser than the required resolution");
    }
    return detail::compatible_result();
}

// Description format: Duration(unit group: ..., resolution: ...) with None markers.
auto DurationType::build_description() const -> std::string {
    std::string text = "Duration(unit group: ";
    text += group_.has_value() ? unit_group_name(*group_) : std::string_view{"None"};
    text += ", resolution: ";
    text += resolution_.has_value() ? resolution_name(*resolution_) : std::string_view{"None"};
    text += ")";
    return text;
}

auto make_duration(std::optional<DurationUnitGroup> group,
                   std::optional<DurationResolution> resolution)
    -> std::shared_ptr<const DurationType> {
    return std::make_shared<const DurationType>(group, resolution);
}

// Predefined Duration forms (FR-013, FR-022). Each accessor returns one shared instance.
auto duration() -> std::shared_ptr<const DurationType> {
    static const auto predefined = make_duration();
    return predefined;
}

auto year_to_month_duration() -> std::shared_ptr<const DurationType> {
    static const auto predefined = make_duration(DurationUnitGroup::YearToMonth);
    return predefined;
}

auto day_to_second_duration() -> std::shared_ptr<const DurationType> {
    static const auto predefined = make_duration(DurationUnitGroup::DayToSecond);
    return predefined;
}

}  // namespace data
