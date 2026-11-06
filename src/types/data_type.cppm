module;

#include <mutex>
#include <string>

export module data.data_type;

import data.type_id;
import data.type_level;
import data.compatibility;

namespace data {

/**
 * @brief Build a string once and return the cached copy on later calls.
 *
 * Initialization is thread-safe. Concurrent first calls build the text once.
 */
export class DescriptionCache {
public:
    DescriptionCache() = default;
    DescriptionCache(const DescriptionCache&) = delete;
    auto operator=(const DescriptionCache&) -> DescriptionCache& = delete;

    /**
     * @brief Get the cached text. Build it with the given builder on first use.
     * @param build Callable that returns the text to cache.
     */
    template <typename Builder>
    [[nodiscard]] auto get(Builder&& build) const -> const std::string& {
        std::call_once(once_, [&] { text_ = build(); });
        return text_;
    }

private:
    mutable std::once_flag once_;
    mutable std::string text_;
};

/**
 * @brief Abstract base for all primitive and composite data types.
 *
 * A data type is immutable. It stores its level during construction and
 * builds its description once on first request.
 */
export class DataType {
public:
    virtual ~DataType() = default;
    DataType(const DataType&) = delete;
    auto operator=(const DataType&) -> DataType& = delete;

    /// Return the stable identifier of this data type.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Return the level computed and stored during construction (FR-021..023).
    [[nodiscard]] auto level() const -> TypeLevel { return level_; }

    /// Return the complete FR-005 description. Build and cache it on first use.
    [[nodiscard]] auto describe() const -> const std::string& {
        return cache_.get([this] { return build_description(); });
    }

    /**
     * @brief Check a provided data type against this required data type.
     * @param provided The provided data type.
     * @return A success result, or the first incompatibility found (FR-006).
     */
    [[nodiscard]] virtual auto check_provided(const DataType& provided) const
        -> CompatibilityResult = 0;

protected:
    DataType(TypeId id, TypeLevel level) : id_(id), level_(level) {}

    /// Format the complete FR-005 description for this data type.
    [[nodiscard]] virtual auto build_description() const -> std::string = 0;

private:
    TypeId id_;
    TypeLevel level_;
    DescriptionCache cache_;
};

/**
 * @brief Create the failure result for data types of different kinds (FR-008, FR-014).
 * @param provided The provided data type.
 * @param required The required data type.
 */
export [[nodiscard]] auto kind_mismatch_result(const DataType& provided, const DataType& required)
    -> CompatibilityResult {
    std::string reason = "the provided type kind ";
    reason += short_name(provided.id());
    reason += " does not match the required type kind ";
    reason += short_name(required.id());
    return incompatible_result(provided.describe(), required.describe(), reason);
}

}  // namespace data
