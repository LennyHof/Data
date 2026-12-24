module;

#include <memory>

export module data.default_provider;

import data.provider;

namespace data {

/**
 * @brief Return the predefined stateless default provider.
 * @return One stable provider suitable for concurrent read-only use.
 */
export [[nodiscard]] auto default_provider() -> const Provider&;

}  // namespace data
