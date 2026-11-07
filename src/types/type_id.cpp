module;

#include <string_view>

module data.type_id;

namespace data {

// The names are the exact stable short names required by FR-003.
auto type_id_name(TypeId id) -> std::string_view {
    switch (id) {
        case TypeId::Integer: return "Integer";
        case TypeId::Float: return "Float";
        case TypeId::String: return "String";
        case TypeId::List: return "List";
        case TypeId::Sequence: return "Sequence";
        case TypeId::Numeric: return "Numeric";
        case TypeId::Collection: return "Collection";
        case TypeId::Sequenceable: return "Sequenceable";
    }
    return "Unknown";
}

}  // namespace data
