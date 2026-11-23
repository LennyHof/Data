module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.float_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

auto storage_name(FloatStorage storage) -> std::string_view {
    return storage == FloatStorage::B32 ? "32 bits" : "64 bits";
}

FloatType::FloatType(std::optional<FloatStorage> storage)
    : PrimitiveType(kTypeId, compute_level(storage), /*values_comparable=*/true,
                    compute_level(storage) == TypeLevel::Access
                        ? std::optional{AccessorId::Float}
                        : std::nullopt),
      storage_(storage) {}

// Provided-versus-required rules for Float (FR-010): an unconstrained
// requirement accepts any float; otherwise provided storage must be present
// and no larger than required storage.
auto FloatType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_float = dynamic_cast<const FloatType*>(&provided);
    if (provided_float == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (storage_.has_value()) {
        if (!provided_float->storage_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required storage is not specified in the provided type");
        }
        if (*provided_float->storage_ > *storage_) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the provided storage is larger than the required storage");
        }
    }
    return detail::compatible_result();
}

// FR-005 format: Float(storage: ...) with a None marker.
auto FloatType::build_description() const -> std::string {
    std::string text = "Float(storage: ";
    text += storage_.has_value() ? storage_name(*storage_) : std::string_view{"None"};
    text += ")";
    return text;
}

// Access requires storage (FR-022).
auto FloatType::compute_level(std::optional<FloatStorage> storage) -> TypeLevel {
    return storage.has_value() ? TypeLevel::Access : TypeLevel::Compare;
}

auto make_float(std::optional<FloatStorage> storage) -> std::shared_ptr<const FloatType> {
    return std::make_shared<const FloatType>(storage);
}

// Predefined Float forms (FR-013). Each accessor returns one shared instance.
auto floating() -> std::shared_ptr<const FloatType> {
    static const auto predefined = make_float();
    return predefined;
}

auto float32() -> std::shared_ptr<const FloatType> {
    static const auto predefined = make_float(FloatStorage::B32);
    return predefined;
}

auto float64() -> std::shared_ptr<const FloatType> {
    static const auto predefined = make_float(FloatStorage::B64);
    return predefined;
}

}  // namespace data
