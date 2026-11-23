module;

#include <memory>
#include <optional>
#include <string>

export module data.date_time_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.time_mode;
import data.type;

namespace data {

/**
 * @brief DateTime data type with an optional Local or Zoned mode.
 */
export class DateTimeType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::DateTime;

    /**
     * @brief Create a date-time data type.
     * @param mode Optional Local or Zoned mode.
     */
    explicit DateTimeType(std::optional<TimeMode> mode = {});

    /// Return the optional mode.
    [[nodiscard]] auto mode() const -> std::optional<TimeMode> { return mode_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::optional<TimeMode> mode_;
};

/**
 * @brief Create a DateTime type.
 * @param mode Optional Local or Zoned mode.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_date_time(std::optional<TimeMode> mode = {})
    -> std::shared_ptr<const DateTimeType>;

/// Predefined unconstrained DateTime.
export [[nodiscard]] auto date_time() -> std::shared_ptr<const DateTimeType>;

/// Predefined Local DateTime.
export [[nodiscard]] auto local_date_time() -> std::shared_ptr<const DateTimeType>;

/// Predefined Zoned DateTime.
export [[nodiscard]] auto zoned_date_time() -> std::shared_ptr<const DateTimeType>;

}  // namespace data
