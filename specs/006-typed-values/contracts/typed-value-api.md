# Contract: Typed Value API

**Branch**: `006-typed-values` | **Date**: 2026-12-18

## Public modules

```text
data.data_type_for
data.int_accessor
data.uint_accessor
data.float_accessor
data.value
```

The additions use the `data` namespace. Standard-library declarations appear in
global module fragments. No public module imports `std`.

## C++ mapping API

```cpp
template <typename T>
concept supported_cpp_value = ...;

template <supported_cpp_value T>
[[nodiscard]] auto data_type_for()
    -> std::shared_ptr<const DataType>;
```

Accepted exact types and results:

```text
std::int8_t    -> int8()
std::int16_t   -> int16()
std::int32_t   -> int32()
std::int64_t   -> int64()
std::uint8_t   -> uint8()
std::uint16_t  -> uint16()
std::uint32_t  -> uint32()
std::uint64_t  -> uint64()
std::float32_t -> float32()
std::float64_t -> float64()
```

Calling the template with another type is constrained away at compile time.

## Concrete accessor additions

```cpp
class Int final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Int;
    explicit Int(std::shared_ptr<const IntegerType> type);
};

class UInt final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::UInt;
    explicit UInt(std::shared_ptr<const IntegerType> type);
};

class Float final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Float;
    explicit Float(std::shared_ptr<const FloatType> type);
};
```

Each type-directed constructor retains the exact supplied type and initializes
embedded storage to zero. The exact validation diagnostics are:

```text
Integer type must be access level.
Integer type must be signed.
Integer type must be unsigned.
Float type must be access level.
```

## Supported accessor concept

```cpp
template <typename T>
concept supported_value_accessor = ...;
```

After removing references and cv qualifiers, `T` is exactly `Int`, `UInt`, or
`Float` and derives from `Accessor`. Generic `Value` operations accept no other
accessor type.

## `Value`

```cpp
class Value final {
public:
    Value() = delete;

    Value(const Value& other);
    Value(Value&& other) noexcept;
    auto operator=(const Value& other) -> Value&;
    auto operator=(Value&&) -> Value& = delete;

    template <supported_value_accessor T>
    explicit Value(T&& accessor);

    explicit Value(std::shared_ptr<const DataType> type);

    template <supported_cpp_value T>
    explicit Value(T value);

    [[nodiscard]] auto data_type() const
        -> std::shared_ptr<const DataType>;

    template <supported_value_accessor T>
    [[nodiscard]] auto as() -> T&;

    template <supported_value_accessor T>
    [[nodiscard]] auto as() const -> const T&;
};
```

## Construction contract

- A moved-in concrete accessor is owned by the `Value` without copying its state.
- A data type must be non-null, Access-level, and have an accessor identifier.
- Type-directed `Int`, `UInt`, and `Float` values use exact supplied types and
  embedded zero storage.
- Direct C++ construction preserves the `data_type_for<T>()` result and then
  applies the concrete accessor's normal range or finite-value validation.
- Unsupported valid identifiers throw:

```text
Value does not support the {accessor-name} accessor.
```

- Failure throws `std::invalid_argument` before a usable `Value` exists.

## Assignment contract

The operation compares accessor identifiers before casting or reading values.
For unlike identifiers it throws:

```text
Value of data type {source-description} cannot be assigned to a value of data type {destination-description}.
```

The destination remains unchanged. For matching identifiers, `Value` invokes the
selected concrete copy assignment. Destination type, storage mode, read-only
checks, source read behavior, range validation, and provider propagation are
therefore unchanged from the concrete accessor contract.

## Narrowing contract

`as<T>()` first compares `T::kAccessorId` with the contained accessor identifier.
On a mismatch it throws:

```text
Value is a {contained-name}, not a {requested-name}.
```

On a match, the mutable overload returns `T&`, and the const overload returns
`const T&`. Neither form copies or transfers ownership.

## Exception contract

`Value` throws `std::invalid_argument` for:

- null or non-Access construction types;
- missing or unsupported accessor identifiers;
- unlike-kind assignment;
- unlike-kind narrowing.

The concrete range, finite-value, signedness, and read-only exceptions propagate
unchanged because they are already `std::invalid_argument`. Adaptor and other
provider exceptions also propagate unchanged and are not wrapped or retried.

## Compile-time availability

- `Value` is not default constructible.
- `Value` is not move assignable.
- `Value` is copy constructible, move constructible, and copy assignable.
- Generic C++ construction is available only for `supported_cpp_value`.
- Generic accessor move construction and `as<T>()` are available only for
  `supported_value_accessor`.
