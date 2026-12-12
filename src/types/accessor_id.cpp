module;

#include <stdexcept>
#include <string_view>

module data.accessor_id;

namespace data {

auto accessor_id_name(AccessorId id) -> std::string_view {
    switch (id) {
        case AccessorId::Boolean: return "Boolean";
        case AccessorId::Int: return "Int";
        case AccessorId::UInt: return "UInt";
        case AccessorId::Float: return "Float";
        case AccessorId::Decimal: return "Decimal";
        case AccessorId::ByteString: return "ByteString";
        case AccessorId::Utf8String: return "Utf8String";
        case AccessorId::Date: return "Date";
        case AccessorId::Time: return "Time";
        case AccessorId::ZonedTime: return "ZonedTime";
        case AccessorId::DateTime: return "DateTime";
        case AccessorId::ZonedDateTime: return "ZonedDateTime";
        case AccessorId::YearToMonthDuration: return "YearToMonthDuration";
        case AccessorId::DayToSecondDuration: return "DayToSecondDuration";
        case AccessorId::List: return "List";
        case AccessorId::Set: return "Set";
        case AccessorId::Map: return "Map";
        case AccessorId::Sequence: return "Sequence";
    }
    throw std::invalid_argument("Unknown accessor identifier");
}

}  // namespace data
