module;

#include <string_view>

module data.type_id;

namespace data {

// The names are the exact stable labels required by FR-002.
auto type_id_name(TypeId id) -> std::string_view {
    switch (id) {
        case TypeId::Boolean: return "Boolean";
        case TypeId::Integer: return "Integer";
        case TypeId::Float: return "Float";
        case TypeId::Decimal: return "Decimal";
        case TypeId::String: return "String";
        case TypeId::Date: return "Date";
        case TypeId::Time: return "Time";
        case TypeId::DateTime: return "DateTime";
        case TypeId::Duration: return "Duration";
        case TypeId::List: return "List";
        case TypeId::Set: return "Set";
        case TypeId::Map: return "Map";
        case TypeId::Sequence: return "Sequence";
        case TypeId::Numeric: return "Numeric";
        case TypeId::Collection: return "Collection";
        case TypeId::Sequenceable: return "Sequenceable";
    }
    return "Unknown";
}

}  // namespace data
