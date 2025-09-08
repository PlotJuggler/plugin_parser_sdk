# WIT Interface Design for Schema Parser

## Overview
This document explains the design decisions for mapping the C++ `SchemaParserBase` interface to WebAssembly Interface Types (WIT) for the Component Model.

## Key Design Decisions

### 1. Type Mappings

#### VarNumber Representation
- **C++ Design**: Uses a `NumberType` enum + 8-byte data array
- **WIT Design**: Uses a `variant` with strongly-typed cases
- **Rationale**: WIT variants provide type safety and automatic memory layout optimization. The Component Model handles the serialization efficiently without manual byte manipulation.

#### BufferView to Buffer
- **C++ Design**: Raw pointer + size (`const uint8_t* data`, `uint32_t size`)
- **WIT Design**: `list<u8>` 
- **Rationale**: WIT lists are the standard way to handle binary data. The Component Model manages memory ownership and lifetime automatically.

### 2. Resource Pattern
- The parser is modeled as a WIT `resource` rather than an interface with free functions
- This allows for stateful parser instances with proper initialization
- Resource lifetime is managed by the Component Model runtime

### 3. Key-Value Pairs
- Defined as separate record types (`number-entry`, `string-entry`, `blob-entry`) instead of tuples
- Provides better type safety and clearer semantics
- Makes the interface more self-documenting

### 4. Configuration Flexibility
- Configuration methods accept/return strings to maintain flexibility
- Allows implementations to use JSON, XML, or other formats
- Avoids locking into a specific configuration schema

## Implementation Considerations

### Memory Management
- The Component Model handles all memory allocation/deallocation
- No manual memory management required
- Binary data (`list<u8>`) is automatically copied between component boundaries

### Performance
- The variant approach for `var-number` may have different performance characteristics than raw byte arrays
- Consider benchmarking for performance-critical paths
- MessagePack alternative (`parse-to-msgpack`) provides a more efficient binary format option

### Compatibility
- The WIT interface maintains functional parity with the C++ interface
- All methods from `SchemaParserBase` are represented
- Additional type safety through WIT's type system

## Usage Example

```wit
// In a component that uses the parser:
import plotjuggler:schema-parser/schema-parser;

// Create parser instance
let parser = schema-parser.parser.new();

// Initialize with ROS message schema
parser.init("geometry_msgs/Pose", schema-definition);

// Parse a message
let flat-msg = parser.parse(serialized-message);

// Access parsed data
for entry in flat-msg.number-data {
    // entry.key is the field index
    // entry.value is the typed numeric value
}
```

## Next Steps for Implementation

1. **Code Generation**: Use `wit-bindgen` to generate C++ bindings from this WIT interface
2. **Adapter Layer**: Create a C++ adapter that bridges between existing `SchemaParserBase` implementations and the generated WIT bindings
3. **Testing**: Implement comprehensive tests for type conversions and edge cases
4. **Optimization**: Profile and optimize the variant-based number handling if needed

## Alternative Designs Considered

### VarNumber as Record with Bytes
```wit
record var-number-alt {
    type: number-type,
    data: list<u8>  // Always 8 bytes
}
```
- **Rejected**: Less type-safe, requires manual serialization/deserialization
- The variant approach is more idiomatic for WIT

### Single Entry Type with Variant Value
```wit
variant field-value {
    number(var-number),
    string(string),
    blob(buffer)
}
record entry {
    key: key-index,
    value: field-value
}
```
- **Rejected**: Would require runtime type checking for each entry
- Separate lists for each type are more efficient for typical usage patterns