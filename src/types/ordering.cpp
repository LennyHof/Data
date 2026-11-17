module;

#include <string_view>

module data.ordering;

namespace data {

auto ordering_name(Ordering ordering) -> std::string_view {
    return ordering == Ordering::Ordered ? "Ordered" : "Unordered";
}

}  // namespace data
