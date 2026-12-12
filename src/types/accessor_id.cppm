module;

#include <string_view>

export module data.accessor_id;

namespace data {

export enum class AccessorId {
    Boolean,
    Int,
    UInt,
    Float,
    Decimal,
    ByteString,
    Utf8String,
    Date,
    Time,
    ZonedTime,
    DateTime,
    ZonedDateTime,
    YearToMonthDuration,
    DayToSecondDuration,
    List,
    Set,
    Map,
    Sequence
};

export [[nodiscard]] auto accessor_id_name(AccessorId id) -> std::string_view;

}  // namespace data
