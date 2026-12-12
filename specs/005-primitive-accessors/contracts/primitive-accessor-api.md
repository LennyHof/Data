# Contract: Primitive Accessor API

**Branch**: `005-primitive-accessors` | **Date**: 2026-12-10

## Public modules

The modules use the `data` namespace:

```text
data.accessor
data.int_adaptor
data.int_accessor
data.uint_adaptor
data.uint_accessor
data.float_adaptor
data.float_accessor
```

Standard-library types are introduced in each module's global module fragment.
No module imports `std`.

## Common accessor contract

```cpp
class Accessor {
public:
    virtual ~Accessor() = default;

    virtual auto data_type() const
        -> std::shared_ptr<const DataType> = 0;

    void set_read_only();
    auto is_read_only() const -> bool;

protected:
    Accessor();
    explicit Accessor(bool read_only);
    void ensure_mutable() const;
};
```

`set_read_only()` is irreversible. `ensure_mutable()` throws `std::invalid_argument`
with exactly:

```text
Unable to update a read-only value.
```

## Adaptor contracts

```cpp
class IntAdaptor {
public:
    virtual ~IntAdaptor() = default;
    virtual void set(const IntegerType& type, std::int64_t value) = 0;
    virtual auto get(const IntegerType& type) const -> std::int64_t = 0;
};

class UIntAdaptor {
public:
    virtual ~UIntAdaptor() = default;
    virtual void set(const IntegerType& type, std::uint64_t value) = 0;
    virtual auto get(const IntegerType& type) const -> std::uint64_t = 0;
};

class FloatAdaptor {
public:
    virtual ~FloatAdaptor() = default;
    virtual void set(const FloatType& type, double value) = 0;
    virtual auto get(const FloatType& type) const -> double = 0;
};
```

The accessor does not catch exceptions from any adaptor operation.

## Int

```cpp
class Int final : public Accessor {
public:
    Int() = delete;
    explicit Int(std::int64_t value);
    Int(std::unique_ptr<IntAdaptor> adaptor,
        std::shared_ptr<const IntegerType> type);

    Int(const Int& other);
    Int(Int&& other) noexcept;
    auto operator=(const Int& other) -> Int&;
    auto operator=(Int&&) -> Int& = delete;

    auto data_type() const -> std::shared_ptr<const DataType> override;
    auto integer_type() const -> std::shared_ptr<const IntegerType>;
    void set(std::int64_t value);
    auto get() const -> std::int64_t;

    auto operator==(const Int& other) const -> bool;
    auto operator<=>(const Int& other) const -> std::strong_ordering;
};
```

- The value constructor uses embedded storage and `int64()`.
- The adaptor constructor requires a non-null Access-level signed integer type and a
  non-null adaptor.
- The exact constructor diagnostics are:

```text
Integer type must be access level.
Integer type must be signed.
Adaptor must not be null.
```

- Out-of-range set or assignment throws:

```text
Value {value} is out of {storage-name} storage range of {minimum} to {maximum}.
```

## UInt

```cpp
class UInt final : public Accessor {
public:
    UInt() = delete;
    explicit UInt(std::uint64_t value);
    UInt(std::unique_ptr<UIntAdaptor> adaptor,
         std::shared_ptr<const IntegerType> type);

    UInt(const UInt& other);
    UInt(UInt&& other) noexcept;
    auto operator=(const UInt& other) -> UInt&;
    auto operator=(UInt&&) -> UInt& = delete;

    auto data_type() const -> std::shared_ptr<const DataType> override;
    auto integer_type() const -> std::shared_ptr<const IntegerType>;
    void set(std::uint64_t value);
    auto get() const -> std::uint64_t;

    auto operator==(const UInt& other) const -> bool;
    auto operator<=>(const UInt& other) const -> std::strong_ordering;
};
```

- The value constructor uses embedded storage and `uint64()`.
- The adaptor constructor requires a non-null Access-level unsigned integer type and a
  non-null adaptor.
- The exact constructor diagnostics are:

```text
Integer type must be access level.
Integer type must be unsigned.
Adaptor must not be null.
```

- Out-of-range set or assignment throws:

```text
Value {value} is out of {storage-name} storage range of 0 to {maximum}.
```

## Float

```cpp
class Float final : public Accessor {
public:
    Float() = delete;
    explicit Float(double value);
    Float(std::unique_ptr<FloatAdaptor> adaptor,
          std::shared_ptr<const FloatType> type);

    Float(const Float& other);
    Float(Float&& other) noexcept;
    auto operator=(const Float& other) -> Float&;
    auto operator=(Float&&) -> Float& = delete;

    auto data_type() const -> std::shared_ptr<const DataType> override;
    auto float_type() const -> std::shared_ptr<const FloatType>;
    void set(double value);
    auto get() const -> double;

    auto operator==(const Float& other) const -> bool;
    auto operator<=>(const Float& other) const -> std::partial_ordering;
};
```

- The value constructor uses embedded storage and `float64()`.
- The adaptor constructor requires a non-null Access-level float type and a non-null
  adaptor.
- The exact constructor diagnostics are:

```text
Float type must be access level.
Adaptor must not be null.
```

- NaN, positive infinity, negative infinity, and finite values outside the associated
  storage range throw:

```text
Value {value} is out of {storage-name} storage range of {minimum} to {maximum}.
```

## Lifetime and update rules

- A copy constructor preserves the associated type, reads once, and creates mutable
  embedded storage.
- A move constructor preserves the associated type and read-only state. It copies an
  embedded value or moves provider ownership.
- A copy assignment first rejects read-only destinations, reads the source, validates
  against the destination type, then updates only the destination's active storage.
  It retains the destination type and active mode.
- A direct read-only update and an assignment into a read-only destination use the
  common exact read-only diagnostic.
- Local validation failures leave the previous destination state unchanged.
- The provider's state after a failed provider update is unspecified.
- No move-assignment operation is available.

## Comparison rules

Comparisons read the represented values and compare those values. Equality and
three-way ordering synthesize `!=`, `<`, `<=`, `>`, and `>=` for each concrete kind.
No comparison overload between different concrete accessor kinds is provided.

## Refined identifier contract

```text
Boolean
Int
UInt
Float
Decimal
ByteString
Utf8String
Date
Time
ZonedTime
DateTime
ZonedDateTime
YearToMonthDuration
DayToSecondDuration
List
Set
Map
Sequence
```

`accessor_id_name()` returns the exact member spelling. An Access-level signed integer
selects `Int`; an unsigned integer selects `UInt`; zoned time and date-time select
their distinct zoned members. Compare-level types and categories have no identifier.

