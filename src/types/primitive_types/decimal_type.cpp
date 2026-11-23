module;

#include <memory>
#include <optional>
#include <string>

module data.decimal_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

namespace {

// Access requires a precision; normalization then guarantees a scale (FR-007).
auto compute_level(const std::optional<unsigned int>& precision) -> TypeLevel {
    return precision.has_value() ? TypeLevel::Access : TypeLevel::Compare;
}

// Reject each invalid definition with its exact mandated diagnostic (FR-007).
void validate(const std::optional<unsigned int>& precision,
              const std::optional<unsigned int>& scale) {
    if (scale.has_value() && !precision.has_value()) {
        detail::throw_invalid_definition(detail::kScaleWithoutPrecision);
    }
    if (!precision.has_value()) {
        return;
    }
    if (*precision == 0) {
        detail::throw_invalid_definition(detail::kDecimalPrecisionTooSmall);
    }
    if (*precision > DecimalType::kMaxPrecision) {
        detail::throw_invalid_definition(
            detail::substitute(detail::kPrecisionTooLarge, std::to_string(*precision)));
    }
    if (scale.has_value() && *scale > *precision) {
        detail::throw_invalid_definition(detail::substitute(
            detail::kScaleGreaterThanPrecision, std::to_string(*scale), std::to_string(*precision)));
    }
}

}  // namespace

// Decimal values are comparable (FR-004). Precision without scale normalizes
// to scale zero; integer digits derive once as precision minus scale (FR-007).
DecimalType::DecimalType(std::optional<unsigned int> precision, std::optional<unsigned int> scale)
    : PrimitiveType(kTypeId, compute_level(precision), /*values_comparable=*/true,
                    compute_level(precision) == TypeLevel::Access
                        ? std::optional{AccessorId::Decimal}
                        : std::nullopt),
      precision_(precision) {
    validate(precision, scale);
    scale_ = precision_.has_value() && !scale.has_value() ? std::optional<unsigned int>{0} : scale;
    if (precision_.has_value()) {
        integer_digits_ = *precision_ - *scale_;
    }
}

// Provided-versus-required rules for Decimal (FR-008): a requirement without
// precision accepts any Decimal; otherwise provided precision and scale must
// be present and no greater than the required values.
auto DecimalType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_decimal = dynamic_cast<const DecimalType*>(&provided);
    if (provided_decimal == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (!precision_.has_value()) {
        return detail::compatible_result();
    }
    if (!provided_decimal->precision_.has_value()) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required precision is not specified in the provided type");
    }
    if (*provided_decimal->precision_ > *precision_) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided precision is greater than the required precision");
    }
    if (*provided_decimal->scale_ > *scale_) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided scale is greater than the required scale");
    }
    return detail::compatible_result();
}

// Description format: Decimal(precision: ..., scale: ...) with None markers.
auto DecimalType::build_description() const -> std::string {
    std::string text = "Decimal(precision: ";
    text += precision_.has_value() ? std::to_string(*precision_) : std::string{"None"};
    text += ", scale: ";
    text += scale_.has_value() ? std::to_string(*scale_) : std::string{"None"};
    text += ")";
    return text;
}

auto make_decimal(std::optional<unsigned int> precision, std::optional<unsigned int> scale)
    -> std::shared_ptr<const DecimalType> {
    return std::make_shared<const DecimalType>(precision, scale);
}

// Predefined unconstrained Decimal (FR-007, FR-022).
auto decimal() -> std::shared_ptr<const DecimalType> {
    static const auto predefined = make_decimal();
    return predefined;
}

}  // namespace data
