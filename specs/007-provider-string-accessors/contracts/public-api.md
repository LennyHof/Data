# Public API Contract: Provider String Accessors

All names are in namespace `data`. Public declarations use Doxygen comments.
The APIs below define the observable contract; exact module implementation
details follow [data-model.md](../data-model.md) and the planning structure.

## Provider

Module: `data.provider`

```cpp
class Provider {
public:
    virtual ~Provider() = default;

    virtual auto make_byte_string(
        std::shared_ptr<const StringType> type)
        -> std::unique_ptr<ByteStringAdaptor> = 0;

    virtual auto make_utf8_string(
        std::shared_ptr<const StringType> type)
        -> std::unique_ptr<Utf8StringAdaptor> = 0;
};
```

Each factory must transfer exclusive ownership. A failure from a provider must
propagate unchanged. Implementations may be extended for additional data kinds.

Module: `data.default_provider`

```cpp
auto default_provider() -> const Provider&;
```

Returns one predefined stateless provider. Repeated calls return the same
object. Concurrent calls require no provider-specific synchronization.

## Adaptor Interfaces

Modules: `data.byte_string_adaptor` and `data.utf8_string_adaptor`

```cpp
class ByteStringAdaptor {
public:
    virtual ~ByteStringAdaptor() = default;
    virtual void set(const StringType& type, std::string_view value) = 0;
    virtual auto get(const StringType& type) const -> std::string_view = 0;
};

class Utf8StringAdaptor {
public:
    virtual ~Utf8StringAdaptor() = default;
    virtual void set(const StringType& type, std::u8string_view value) = 0;
    virtual auto get(const StringType& type) const
        -> std::u8string_view = 0;
};
```

Custom adaptors implement both operations, receive the exact retained
`StringType`, and exclusively belong to the accessor after transfer. Read,
write, and allocation failures propagate unchanged. Returned views are borrowed.

## Concrete Accessors

Modules: `data.byte_string_accessor` and `data.utf8_string_accessor`

```cpp
class ByteString final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::ByteString;

    ByteString() = delete;
    explicit ByteString(std::shared_ptr<const StringType> type);
    ByteString(std::unique_ptr<ByteStringAdaptor> adaptor,
               std::shared_ptr<const StringType> type);

    ByteString(const ByteString&);
    ByteString(ByteString&&) noexcept;
    auto operator=(const ByteString&) -> ByteString&;
    auto operator=(ByteString&&) -> ByteString& = delete;

    auto data_type() const -> std::shared_ptr<const DataType> override;
    auto string_type() const -> std::shared_ptr<const StringType>;
    void set(std::string_view value);
    auto get() const -> std::string_view;

    auto operator==(const ByteString&) const -> bool;
    auto operator<=>(const ByteString&) const -> std::strong_ordering;
};

class Utf8String final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Utf8String;

    Utf8String() = delete;
    explicit Utf8String(std::shared_ptr<const StringType> type);
    Utf8String(std::unique_ptr<Utf8StringAdaptor> adaptor,
               std::shared_ptr<const StringType> type);

    Utf8String(const Utf8String&);
    Utf8String(Utf8String&&) noexcept;
    auto operator=(const Utf8String&) -> Utf8String&;
    auto operator=(Utf8String&&) -> Utf8String& = delete;

    auto data_type() const -> std::shared_ptr<const DataType> override;
    auto string_type() const -> std::shared_ptr<const StringType>;
    void set(std::u8string_view value);
    auto get() const -> std::u8string_view;

    auto operator==(const Utf8String&) const -> bool;
    auto operator<=>(const Utf8String&) const -> std::strong_ordering;
};
```

### Validation order and diagnostics

1. Reject a null or non-Access string type with
   `String type must be access level.`
2. Reject wrong encoding with:
   - `String type encoding must be Byte.`
   - `String type encoding must be Utf8.`
3. For custom construction, reject a null adaptor with the established
   adaptor diagnostic.
4. Reject updates to read-only accessors before provider delegation.
5. Reject a value over the configured fixed boundary before provider
   delegation.

Comparison delegates reads and compares current views. Equality, inequality,
and ordering follow the C++ string-view lexicographic behavior. Embedded null
bytes and empty values remain ordinary data.

## String Type Mapping

`data_type_for<std::string_view>()` returns `byte_string()`.

`data_type_for<std::u8string_view>()` returns `utf8_string()`.

No existing numeric mapping changes.

## Value

The supported accessor concept additionally admits `ByteString` and
`Utf8String`.

New constructors:

```cpp
explicit Value(std::string_view value);
explicit Value(std::u8string_view value);
```

Construction from an access-level `StringType` uses the matching accessor and
the default provider. Copy, assignment, and `as<T>` behavior follows the
concrete accessor contracts. Unlike accessor IDs are rejected before source
reads or destination updates and retain the existing `Value` diagnostic.
