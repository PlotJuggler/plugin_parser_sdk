# Serialization of the results

The results of the parser is expressed as vectors of key/value.

For reference, this is the Flatmessage type:

```cpp
struct FlatMessage {
  std::vector<std::pair<std::string, VarNumber>> numbers;
  std::vector<std::pair<std::string, std::string>> strings;
  std::vector<std::pair<std::string, ConstBufferView>> blobs;
};
```

Note that the **numbers** map (the one containing numbers) may contain a special key/value having

- key equal to **"__timestamp"** 
- value with type **BuiltinType::TIME**

The main application will treat differently, i.e. use as timestamp of the message in nonseconds.


## MsgPack serialization (SchemaParserBase::parseToMsgPack)

The structure of the [Message Pack](https://msgpack.org/) is hardcoded and will always
contain 3 consecutive **maps**. 

The key of a map is always a `string`. The second element of the key/value pair changes according to the map:

- **Numbers**: array of 2 elements, being the first the encoded `BuiltinType` and the second the actual value (integer / floating point / bool).

- **Strings**: a string

- **Blobs**:  array of 2 elements, being the first the offset in memory 
pointing to the beginning of the blob (with respect to the beginning of the raw message), followed by the size of the blob.


## Custom Serialization (SchemaParserBase::parseToFlatMsg)

The structure is very similar to the previous one. But we do serialization by hand, using little-endian.

- The message will contain 3 consecutive maps: **Numbers**, **Strings**, **Blobs**.

- Each map start with a `uint32_t` value containing the size of the map (number of pairs)

- A `string` is always represented as a `uint16_t`representing the S number of characters, followed by the S character themselves.

- A number is 1 bytes, representing `BuiltinType` followed by the number itself, where the amount of bytes is consistent with the type, for instance 2 for `int16_t`, 4 for `float` and 8 for `double`.

- A blob is represented as 2 consecutive `uint32_t`numbers, being the first the offset in memory 
pointing to the beginning of the blob (with respect to the beginning of the raw message), followed by the size of the blob.
