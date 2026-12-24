# Data Model: Provider String Accessors

## Provider

| Field/Operation | Type | Rule |
|---|---|---|
| `make_byte_string` | `shared_ptr<const StringType>` → `unique_ptr<ByteStringAdaptor>` | Input must select a Byte access-level type; implementation may throw and must propagate its failure. |
| `make_utf8_string` | `shared_ptr<const StringType>` → `unique_ptr<Utf8StringAdaptor>` | Input must select a UTF-8 access-level type; implementation may throw and must propagate its failure. |

The provider is a stateless factory contract. It does not own adaptors after a
factory call. New adaptor kinds can be added as separate virtual operations in
a source-compatible extension only when the compatibility policy permits it.

## Default Provider

- One predefined object is returned by `default_provider()`.
- The object has no mutable semantic state.
- Every call returns a new default adaptor.
- Object identity is stable for repeated and concurrent callers.

## Byte String Adaptor

| Operation | Input | Output | Contract |
|---|---|---|---|
| `set` | `StringType`, `std::string_view` | none | Stores exact bytes or throws unchanged. |
| `get` | `StringType` | `std::string_view` | Returns exact stored bytes or throws unchanged. |

The caller exclusively owns the adaptor. Its returned view is borrowed and
remains valid until the next mutation or destruction unless an implementation
documents a longer lifetime.

## UTF-8 String Adaptor

| Operation | Input | Output | Contract |
|---|---|---|---|
| `set` | `StringType`, `std::u8string_view` | none | Stores exact code units or throws unchanged. |
| `get` | `StringType` | `std::u8string_view` | Returns exact stored data or throws unchanged. |

The caller exclusively owns the adaptor. No malformed-sequence validation,
normalization, conversion, or locale behavior occurs.

## Default Temporary Stores

| String type storage | Byte store initialization | UTF-8 store initialization | Semantic write limit |
|---|---|---|---|
| Fixed Size | `resize(n)` | Invalid type; cannot reach accessor | Byte: `n` |
| Fixed Capacity | `reserve(n)` | `reserve(n)` | Byte: `n`; UTF-8: `n` code units |
| Initial Capacity | `reserve(n)` | `reserve(n)` | None |
| Variable Size | Empty | Empty | None |

Updates replace temporary contents without transformation or truncation.

## ByteString Accessor

| State | Representation | Invariant |
|---|---|---|
| Type | `shared_ptr<const StringType>` | Non-null, Access level, Byte encoding |
| Storage owner | `unique_ptr<ByteStringAdaptor>` | Non-null after construction; exclusively owned |
| Read-only | inherited `Accessor` state | Mutable false permits updates; true rejects before delegation |
| Accessor identity | `AccessorId::ByteString` | Always constant for this concrete class |

### Transitions

- **Construction from type**: validate type and encoding, then request a new
  adaptor from `default_provider()`.
- **Construction from adaptor**: validate type and encoding, then reject a null
  adaptor and retain exclusive ownership.
- **Copy construction**: request a default adaptor for the source type; read the
  source once and set the new adaptor; destination starts mutable.
- **Copy assignment**: reject if destination is read-only, validate source
  length against destination storage, then call destination `set`.
- **Move construction**: transfer type, adaptor, and read-only state without
  provider read or write.
- **Update**: validate read-only and storage bound, then delegate once.

## Utf8String Accessor

The state and transitions match `ByteString`, with `AccessorId::Utf8String`,
UTF-8 encoding, `std::u8string_view`, and a `Utf8StringAdaptor`. Fixed Capacity
is its only configured upper bound because UTF-8 Fixed Size types are invalid.

## Value

`Value` exclusively owns one `Accessor`. Supported accessor identifiers become:

- `Int`
- `UInt`
- `Float`
- `ByteString`
- `Utf8String`

String `Value` construction:

1. A supplied `DataType` must be Access level and identify a supported string
   kind.
2. Dynamic type and encoding checks select the exact concrete accessor.
3. The accessor obtains default-provider storage.
4. A direct view constructor initializes that storage from the supplied view.

Copy and assignment reuse the selected accessor's copy behavior. Assignment
requires matching accessor identifiers before either source read or destination
write.

## String View Mapping

| C++ input | Predefined data type | Concrete accessor |
|---|---|---|
| `std::string_view` | `byte_string()` | `ByteString` |
| `std::u8string_view` | `utf8_string()` | `Utf8String` |

Existing numeric mappings remain unchanged.
