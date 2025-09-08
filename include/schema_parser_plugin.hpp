#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "parser_types.hpp"

namespace PJ {

class SchemaParserBase {
 public:
  virtual ~SchemaParserBase() = default;

  // Semicolon separated list of supported encodings
  virtual std::string supportedEncodings() const = 0;

  // See PARAMETERS_MODEL.md for details
  virtual std::string parameterModelYAML(const std::string &encoding) const = 0;

  /**
   * Initialize the schema parser with the given parameters.
   *
   * @param msg_encoding The encoding of the messages to parse
   * (e.g. "json", "protobuf", "ros1msg", "ros2msg".)
   * @param schema The schema definition (empty if it is schema-less, like JSON)
   * @param topic_type The topic type, needed when schema contains more than one
   * type, like protobuf, ROS1, ROS2
   */
  virtual bool init(const std::string &msg_encoding,  //
                    const std::string &schema,        //
                    const std::string &topic_type,    //
                    const std::string &parameters_yaml) = 0;

  // Result will be parsed into msgpack format
  virtual bool parseToMsgPack(ConstBufferView message,
                              std::vector<uint8_t> &msgpack_output) = 0;

  // Result will be parsed into serialized FlatMessage
  virtual bool parseToFlatMsg(ConstBufferView message,
                              std::vector<uint8_t> &serialized_output) = 0;

  // Result will be parsed into FlatMessage
  virtual bool parse(ConstBufferView message, FlatMessage &output) = 0;
};

}  // namespace PJ
