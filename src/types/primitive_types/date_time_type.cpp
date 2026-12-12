module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.date_time_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.time_mode;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

// Access requires a mode; DateTime values are comparable (FR-010, FR-004).
DateTimeType::DateTimeType(std::optional<TimeMode> mode)
    : PrimitiveType(kTypeId,
                    mode.has_value() ? TypeLevel::Access : TypeLevel::Compare,
                    /*values_comparable=*/true,
                    mode.has_value()
                        ? std::optional{mode == TimeMode::Local
                                            ? AccessorId::DateTime
                                            : AccessorId::ZonedDateTime}
                        : std::nullopt),
      mode_(mode) {}

// Provided-versus-required rules for DateTime (FR-010): a requirement without
// a mode accepts any DateTime; a mode-specific requirement needs the same
// provided mode.
auto DateTimeType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_date_time = dynamic_cast<const DateTimeType*>(&provided);
    if (provided_date_time == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (!mode_.has_value()) {
        return detail::compatible_result();
    }
    if (!provided_date_time->mode_.has_value()) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required mode is not specified in the provided type");
    }
    if (*provided_date_time->mode_ != *mode_) {
        return detail::incompatible_result(provided.describe(), describe(),
                                           "the modes do not match");
    }
    return detail::compatible_result();
}

// Description format: DateTime(mode: ...) with a None marker.
auto DateTimeType::build_description() const -> std::string {
    std::string text = "DateTime(mode: ";
    text += mode_.has_value() ? time_mode_name(*mode_) : std::string_view{"None"};
    text += ")";
    return text;
}

auto make_date_time(std::optional<TimeMode> mode) -> std::shared_ptr<const DateTimeType> {
    return std::make_shared<const DateTimeType>(mode);
}

// Predefined DateTime forms (FR-010, FR-022). Each accessor returns one shared instance.
auto date_time() -> std::shared_ptr<const DateTimeType> {
    static const auto predefined = make_date_time();
    return predefined;
}

auto local_date_time() -> std::shared_ptr<const DateTimeType> {
    static const auto predefined = make_date_time(TimeMode::Local);
    return predefined;
}

auto zoned_date_time() -> std::shared_ptr<const DateTimeType> {
    static const auto predefined = make_date_time(TimeMode::Zoned);
    return predefined;
}

}  // namespace data
