module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.integer_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

auto encoding_name(IntegerEncoding encoding) -> std::string_view {
    return encoding == IntegerEncoding::Signed ? "Signed" : "Unsigned";
}

auto storage_name(IntegerStorage storage) -> std::string_view {
    switch (storage) {
        case IntegerStorage::B8: return "8 bits";
        case IntegerStorage::B16: return "16 bits";
        case IntegerStorage::B32: return "32 bits";
        case IntegerStorage::B64: return "64 bits";
    }
    return "Unknown";
}

IntegerType::IntegerType(std::optional<IntegerEncoding> encoding,
                         std::optional<IntegerStorage> storage)
    : PrimitiveType(
          kTypeId, compute_level(encoding, storage), /*values_comparable=*/true,
          compute_level(encoding, storage) == TypeLevel::Access
              ? std::optional{encoding == IntegerEncoding::Signed
                                  ? AccessorId::Int
                                  : AccessorId::UInt}
              : std::nullopt),
      encoding_(encoding),
      storage_(storage) {}

// Provided-versus-required rules for Integer (FR-009): each required property
// must be present in the provided type; encodings must match; provided
// storage must be no larger than required storage.
auto IntegerType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_integer = dynamic_cast<const IntegerType*>(&provided);
    if (provided_integer == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (encoding_.has_value()) {
        if (!provided_integer->encoding_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required encoding is not specified in the provided type");
        }
        if (*provided_integer->encoding_ != *encoding_) {
            return detail::incompatible_result(provided.describe(), describe(),
                                               "the encodings do not match");
        }
    }
    if (storage_.has_value()) {
        if (!provided_integer->storage_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required storage is not specified in the provided type");
        }
        if (*provided_integer->storage_ > *storage_) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the provided storage is larger than the required storage");
        }
    }
    return detail::compatible_result();
}

// FR-005 format: Integer(encoding: ..., storage: ...) with None markers.
auto IntegerType::build_description() const -> std::string {
    std::string text = "Integer(encoding: ";
    text += encoding_.has_value() ? encoding_name(*encoding_) : std::string_view{"None"};
    text += ", storage: ";
    text += storage_.has_value() ? storage_name(*storage_) : std::string_view{"None"};
    text += ")";
    return text;
}

// Access requires both encoding and storage (FR-022).
auto IntegerType::compute_level(std::optional<IntegerEncoding> encoding,
                                std::optional<IntegerStorage> storage) -> TypeLevel {
    return encoding.has_value() && storage.has_value() ? TypeLevel::Access : TypeLevel::Compare;
}

auto make_integer(std::optional<IntegerEncoding> encoding, std::optional<IntegerStorage> storage)
    -> std::shared_ptr<const IntegerType> {
    return std::make_shared<const IntegerType>(encoding, storage);
}

// Predefined Integer forms (FR-013). Each accessor returns one shared instance.
auto integer() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer();
    return predefined;
}

auto int8() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B8);
    return predefined;
}

auto int16() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B16);
    return predefined;
}

auto int32() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B32);
    return predefined;
}

auto int64() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B64);
    return predefined;
}

auto uint8() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B8);
    return predefined;
}

auto uint16() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B16);
    return predefined;
}

auto uint32() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B32);
    return predefined;
}

auto uint64() -> std::shared_ptr<const IntegerType> {
    static const auto predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B64);
    return predefined;
}

}  // namespace data
