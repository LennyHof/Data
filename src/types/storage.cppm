module;

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

export module data.storage;

namespace data {

/**
 * @brief Storage descriptor shared by String and List types.
 *
 * A Storage value is immutable. Construction validates the mode and value
 * pairing and rejects invalid definitions.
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
     *         or the value is zero.
     */
    explicit Storage(Mode mode, std::optional<std::size_t> value = {});

    /// Return the storage mode.
    [[nodiscard]] auto mode() const -> Mode { return mode_; }

    /// Return the size or capacity count, when one is defined.
    [[nodiscard]] auto value() const -> std::optional<std::size_t> { return value_; }

    /// Two storage values are equal only when mode and value both match.
    [[nodiscard]] friend auto operator==(const Storage&, const Storage&) -> bool = default;

    /**
     * @brief Render this storage for a type description.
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
export [[nodiscard]] auto mode_name(Storage::Mode mode) -> std::string_view;

}  // namespace data
