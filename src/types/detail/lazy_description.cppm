module;

#include <mutex>
#include <string>

export module data.detail:lazy_description;

namespace data::detail {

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
     * @return The cached text.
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

}  // namespace data::detail
