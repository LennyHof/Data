module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

module data.string_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.storage;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

auto encoding_name(StringEncoding encoding) -> std::string_view {
    return encoding == StringEncoding::Byte ? "Byte" : "UTF-8";
}

StringType::StringType(std::optional<StringEncoding> encoding, std::optional<Storage> storage)
    : PrimitiveType(
          kTypeId, compute_level(encoding, storage), /*values_comparable=*/true,
          compute_level(encoding, storage) == TypeLevel::Access
              ? std::optional{encoding == StringEncoding::Byte ? AccessorId::ByteString
                                                               : AccessorId::Utf8String}
              : std::nullopt),
      encoding_(encoding),
      storage_(storage) {
    // Reject fixed-size UTF-8 strings with the exact diagnostic (FR-012).
    if (encoding_ == StringEncoding::Utf8 && storage_.has_value() &&
        storage_->mode() == Storage::Mode::FixedSize) {
        detail::throw_invalid_definition(detail::kFixedSizeUtf8String);
    }
}

// Provided-versus-required rules for String (FR-011): each required property
// must be present in the provided type and match; when both specify storage,
// the mode and any numeric value must both match.
auto StringType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_string = dynamic_cast<const StringType*>(&provided);
    if (provided_string == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (encoding_.has_value()) {
        if (!provided_string->encoding_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required encoding is not specified in the provided type");
        }
        if (*provided_string->encoding_ != *encoding_) {
            return detail::incompatible_result(provided.describe(), describe(),
                                               "the encodings do not match");
        }
    }
    if (storage_.has_value()) {
        if (!provided_string->storage_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required storage is not specified in the provided type");
        }
        if (!(*provided_string->storage_ == *storage_)) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the storage modes or their size or capacity values do not match");
        }
    }
    return detail::compatible_result();
}

// FR-005 format: String(encoding: ..., storage: ...) with None markers.
auto StringType::build_description() const -> std::string {
    std::string text = "String(encoding: ";
    text += encoding_.has_value() ? encoding_name(*encoding_) : std::string_view{"None"};
    text += ", storage: ";
    text += storage_.has_value() ? storage_->describe() : std::string{"None"};
    text += ")";
    return text;
}

// Access requires both encoding and storage (FR-022).
auto StringType::compute_level(const std::optional<StringEncoding>& encoding,
                               const std::optional<Storage>& storage) -> TypeLevel {
    return encoding.has_value() && storage.has_value() ? TypeLevel::Access : TypeLevel::Compare;
}

auto make_string(std::optional<StringEncoding> encoding, std::optional<Storage> storage)
    -> std::shared_ptr<const StringType> {
    return std::make_shared<const StringType>(encoding, storage);
}

// Predefined String forms (FR-013). Each accessor returns one shared instance.
auto string() -> std::shared_ptr<const StringType> {
    static const auto predefined = make_string();
    return predefined;
}

auto byte_string() -> std::shared_ptr<const StringType> {
    static const auto predefined =
        make_string(StringEncoding::Byte, Storage(Storage::Mode::VariableSize));
    return predefined;
}

auto utf8_string() -> std::shared_ptr<const StringType> {
    static const auto predefined =
        make_string(StringEncoding::Utf8, Storage(Storage::Mode::VariableSize));
    return predefined;
}

}  // namespace data
