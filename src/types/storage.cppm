module;

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

export module data.storage;

namespace data {

/**
 * @brief Storage descriptor shared by String and List types (FR-011, FR-015).
 *
 * A Storage value is immutable. Construction validates the mode and value
 * pairing and rejects invalid definitions (FR-029).
 */
export class Storage {
public:
    /// Storage modes for String and List types.
    enum class Mode {
        FixedSize,        ///< Exact size; the value is required.
        FixedCapacity,    ///< Growth up to the capacity; the value is required.
        InitialCapacity,  ///< Initial capacity with further growth; the value is required.
        VariableSize      ///< Starts empty and grows; no value is permitted.
    };

    /**
     * @brief Create a storage descriptor.
     * @param mode The storage mode.
     * @param value The size or capacity count; required for sized modes.
     * @throws std::invalid_argument When the mode and value pairing is invalid
     *         or the value is zero (FR-029).
     */
    explicit Storage(Mode mode, std::optional<std::size_t> value = {})
        : mode_(mode), value_(value) {
        validate();
    }

    /// Return the storage mode.
    [[nodiscard]] auto mode() const -> Mode { return mode_; }

    /// Return the size or capacity count, when one is defined.
    [[nodiscard]] auto value() const -> std::optional<std::size_t> { return value_; }

    /// Two storage values are equal only when mode and value both match.
    [[nodiscard]] friend auto operator==(const Storage&, const Storage&) -> bool = default;

    /**
     * @brief Render this storage for an FR-005 description.
     * @return The mode name, with the numeric value in parentheses when one is
     *         defined, for example "Fixed Size(10)".
     */
    [[nodiscard]] auto describe() const -> std::string;

private:
    void validate() const;

    Mode mode_;
    std::optional<std::size_t> value_;
};

/**
 * @brief Return the display name for a storage mode.
 * @param mode The storage mode.
 * @return The name, for example "Fixed Size".
 */
export [[nodiscard]] constexpr auto mode_name(Storage::Mode mode) -> std::string_view {
    switch (mode) {
        case Storage::Mode::FixedSize: return "Fixed Size";
        case Storage::Mode::FixedCapacity: return "Fixed Capacity";
        case Storage::Mode::InitialCapacity: return "Initial Capacity";
        case Storage::Mode::VariableSize: return "Variable Size";
    }
    return "Unknown";
}

auto Storage::describe() const -> std::string {
    std::string text{mode_name(mode_)};
    if (value_.has_value()) {
        text += "(";
        text += std::to_string(*value_);
        text += ")";
    }
    return text;
}

void Storage::validate() const {
    // Reject a zero count before the mode checks (FR-029).
    if (value_.has_value() && *value_ == 0) {
        throw std::invalid_argument("Storage size or capacity must be greater than zero");
    }
    switch (mode_) {
        case Mode::FixedSize:
            if (!value_.has_value()) {
                throw std::invalid_argument("Fixed Size storage is specified, but not its size");
            }
            break;
        case Mode::FixedCapacity:
            if (!value_.has_value()) {
                throw std::invalid_argument(
                    "Fixed Capacity storage is specified, but not its capacity");
            }
            break;
        case Mode::InitialCapacity:
            if (!value_.has_value()) {
                throw std::invalid_argument(
                    "Initial Capacity storage is specified, but not its capacity");
            }
            break;
        case Mode::VariableSize:
            if (value_.has_value()) {
                throw std::invalid_argument(
                    "Variable Size storage does not accept a size or capacity value");
            }
            break;
    }
}

}  // namespace data
