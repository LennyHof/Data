module;

#include <memory>
#include <optional>
#include <string>

export module data.time_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.time_mode;
import data.type;

namespace data {

/**
 * @brief Time data type with an optional Local or Zoned mode.
 */
export class TimeType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Time;

    /**
     * @brief Create a time data type.
     * @param mode Optional Local or Zoned mode.
     */
    explicit TimeType(std::optional<TimeMode> mode = {});

    /// Return the optional mode.
    [[nodiscard]] auto mode() const -> std::optional<TimeMode> { return mode_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::optional<TimeMode> mode_;
};

/**
 * @brief Create a Time type.
 * @param mode Optional Local or Zoned mode.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_time(std::optional<TimeMode> mode = {})
    -> std::shared_ptr<const TimeType>;

/// Predefined unconstrained Time.
export [[nodiscard]] auto time_type() -> std::shared_ptr<const TimeType>;

/// Predefined Local Time.
export [[nodiscard]] auto local_time() -> std::shared_ptr<const TimeType>;

/// Predefined Zoned Time.
export [[nodiscard]] auto zoned_time() -> std::shared_ptr<const TimeType>;

}  // namespace data
