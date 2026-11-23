module;

#include <memory>
#include <string>
#include <utility>

module data.sequence_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

SequenceType::SequenceType(std::shared_ptr<const Type> element_type)
    : CompositeType(kTypeId, compute_level(element_type), /*values_comparable=*/false,
                    compute_level(element_type) == TypeLevel::Access
                        ? std::optional{AccessorId::Sequence}
                        : std::nullopt),
      element_(std::move(element_type)) {}

// Provided-versus-required rules for Sequence (FR-019): an unconstrained
// required Sequence accepts any Sequence; otherwise the provided Sequence
// must specify a compatible element type.
auto SequenceType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_sequence = dynamic_cast<const SequenceType*>(&provided);
    if (provided_sequence == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (element_ != nullptr) {
        return check_element_constraint(*provided_sequence, provided.describe(), "Sequence",
                                        *element_, describe(), "Sequence");
    }
    return detail::compatible_result();
}

// FR-005 format: Sequence(element type: ...) with a None marker.
auto SequenceType::build_description() const -> std::string {
    std::string text = "Sequence(element type: ";
    text += element_description(*this);
    text += ")";
    return text;
}

// Access requires an Access-level element type (FR-023).
auto SequenceType::compute_level(const std::shared_ptr<const Type>& element_type) -> TypeLevel {
    return element_type != nullptr && element_type->level() == TypeLevel::Access
               ? TypeLevel::Access
               : TypeLevel::Compare;
}

auto make_sequence(std::shared_ptr<const Type> element_type)
    -> std::shared_ptr<const SequenceType> {
    return std::make_shared<const SequenceType>(std::move(element_type));
}

// Predefined unspecified Sequence (FR-020).
auto sequence() -> std::shared_ptr<const SequenceType> {
    static const auto predefined = make_sequence();
    return predefined;
}

}  // namespace data
