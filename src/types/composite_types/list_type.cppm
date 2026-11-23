module;

#include <memory>
#include <optional>
#include <string>

export module data.list_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.composite_type;
import data.storage;
import data.type;

namespace data {

/**
 * @brief List data type: an ordered grouping that may contain duplicate
 *        values, with optional element type and storage.
 */
export class ListType final : public CompositeType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::List;

    /**
     * @brief Create a list data type.
     * @param element_type Optional element type.
     * @param storage Optional storage descriptor; requires an element type.
     * @throws std::invalid_argument For storage without an element type.
     */
    explicit ListType(std::shared_ptr<const Type> element_type = nullptr,
                      std::optional<Storage> storage = {});

    /// Return the optional element type.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    /// Return the optional storage descriptor.
    [[nodiscard]] auto storage() const -> std::optional<Storage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    [[nodiscard]] static auto compute_level(const std::shared_ptr<const Type>& element_type,
                                            const std::optional<Storage>& storage) -> TypeLevel;

    std::shared_ptr<const Type> element_;
    std::optional<Storage> storage_;
};

/**
 * @brief Create a List type.
 * @param element_type Optional element type.
 * @param storage Optional storage descriptor; requires an element type.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For storage without an element type.
 */
export [[nodiscard]] auto make_list(std::shared_ptr<const Type> element_type = nullptr,
                                    std::optional<Storage> storage = {})
    -> std::shared_ptr<const ListType>;

/// Predefined unspecified List.
export [[nodiscard]] auto list() -> std::shared_ptr<const ListType>;

}  // namespace data
