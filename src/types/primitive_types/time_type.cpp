module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.time_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.time_mode;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

// Access requires a mode; Time values are comparable (FR-010, FR-004).
TimeType::TimeType(std::optional<TimeMode> mode)
    : PrimitiveType(kTypeId,
                    mode.has_value() ? TypeLevel::Access : TypeLevel::Compare,
                    /*values_comparable=*/true,
                    mode.has_value()
                        ? std::optional{mode == TimeMode::Local
                                            ? AccessorId::Time
                                            : AccessorId::ZonedTime}
                        : std::nullopt),
      mode_(mode) {}

// Provided-versus-required rules for Time (FR-010): a requirement without a
// mode accepts any Time; a mode-specific requirement needs the same provided
// mode.
auto TimeType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_time = dynamic_cast<const TimeType*>(&provided);
    if (provided_time == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (!mode_.has_value()) {
        return detail::compatible_result();
    }
    if (!provided_time->mode_.has_value()) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required mode is not specified in the provided type");
    }
    if (*provided_time->mode_ != *mode_) {
        return detail::incompatible_result(provided.describe(), describe(),
                                           "the modes do not match");
    }
    return detail::compatible_result();
}

// Description format: Time(mode: ...) with a None marker.
auto TimeType::build_description() const -> std::string {
    std::string text = "Time(mode: ";
    text += mode_.has_value() ? time_mode_name(*mode_) : std::string_view{"None"};
    text += ")";
    return text;
}

auto make_time(std::optional<TimeMode> mode) -> std::shared_ptr<const TimeType> {
    return std::make_shared<const TimeType>(mode);
}

// Predefined Time forms (FR-010, FR-022). Each accessor returns one shared instance.
auto time_type() -> std::shared_ptr<const TimeType> {
    static const auto predefined = make_time();
    return predefined;
}

auto local_time() -> std::shared_ptr<const TimeType> {
    static const auto predefined = make_time(TimeMode::Local);
    return predefined;
}

auto zoned_time() -> std::shared_ptr<const TimeType> {
    static const auto predefined = make_time(TimeMode::Zoned);
    return predefined;
}

}  // namespace data
