module;

#include <string_view>

module data.time_mode;

namespace data {

auto time_mode_name(TimeMode mode) -> std::string_view {
    return mode == TimeMode::Local ? "Local" : "Zoned";
}

}  // namespace data
