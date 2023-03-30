#ifndef __TYPE_KIND_H__
#define __TYPE_KIND_H__

#include <string>

namespace dds {
namespace xtypes {
    typedef uint8_t TypeKind;
    // Primitive TKs
    const TypeKind TK_NONE = 0x00;
    const TypeKind TK_BOOLEAN = 0x01;
    const TypeKind TK_BYTE = 0x02;
    const TypeKind TK_INT16 = 0x03;
    const TypeKind TK_INT32 = 0x04;
    const TypeKind TK_INT64 = 0x05;
    const TypeKind TK_UINT16 = 0x06;
    const TypeKind TK_UINT32 = 0x07;
    const TypeKind TK_UINT64 = 0x08;
    const TypeKind TK_FLOAT32 = 0x09;
    const TypeKind TK_FLOAT64 = 0x0A;
    const TypeKind TK_FLOAT128 = 0x0B;
    const TypeKind TK_INT8 = 0x0C;
    const TypeKind TK_UINT8 = 0x0D;
    const TypeKind TK_CHAR8 = 0x10;
    const TypeKind TK_CHAR16 = 0x11;
    // String TKs
    const TypeKind TK_STRING8 = 0x20;
    const TypeKind TK_STRING16 = 0x21;
    // Constructed/Named types
    const TypeKind TK_ALIAS = 0x30;
 
    // Enumerated TKs
    const TypeKind TK_ENUM = 0x40;
    const TypeKind TK_BITMASK = 0x41;
    // Structured TKs
    const TypeKind TK_ANNOTATION = 0x50;
    const TypeKind TK_STRUCTURE = 0x51;
    const TypeKind TK_UNION = 0x52;
    const TypeKind TK_BITSET = 0x53;

    // Collection TKs
    const TypeKind TK_SEQUENCE = 0x60;
    const TypeKind TK_ARRAY = 0x61;
    const TypeKind TK_MAP = 0x62;

    const std::string TKNAME_BOOLEAN = "bool";
    const std::string TKNAME_INT16 = "int16_t";
    const std::string TKNAME_UINT16 = "uint16_t";
    const std::string TKNAME_INT32 = "int32_t";
    const std::string TKNAME_UINT32 = "uint32_t";
    const std::string TKNAME_INT64 = "int64_t";
    const std::string TKNAME_UINT64 = "uint64_t";
    const std::string TKNAME_CHAR8 = "char";
    const std::string TKNAME_BYTE = "octet";
    const std::string TKNAME_INT8 = "int8_t";
    const std::string TKNAME_UINT8 = "uint8_t";
    const std::string TKNAME_CHAR16 = "wchar";
    const std::string TKNAME_CHAR16T = "wchar_t";
    const std::string TKNAME_FLOAT32 = "float";
    const std::string TKNAME_FLOAT64 = "double";
    const std::string TKNAME_FLOAT128 = "longdouble";

    const std::string TKNAME_STRING8 = "string";
    const std::string TKNAME_STRING16 = "wstring";
    const std::string TKNAME_ALIAS = "alias";
    const std::string TKNAME_ENUM = "enum";
    const std::string TKNAME_BITMASK = "bitmask";
    const std::string TKNAME_ANNOTATION = "annotation";
    const std::string TKNAME_STRUCTURE = "structure";
    const std::string TKNAME_UNION = "union";
    const std::string TKNAME_BITSET = "bitset";
    const std::string TKNAME_SEQUENCE = "sequence";
    const std::string TKNAME_ARRAY = "array";
    const std::string TKNAME_MAP = "map";

    const std::string CONST_TRUE = "true";
    const std::string CONST_FALSE = "false";

    const std::string ANNOTATION_KEY_ID = "key";
    const std::string ANNOTATION_EPKEY_ID = "Key";
    const std::string ANNOTATION_TOPIC_ID = "Topic";
    const std::string ANNOTATION_EXTENSIBILITY_ID = "extensibility";
    const std::string ANNOTATION_FINAL_ID = "final";
    const std::string ANNOTATION_APPENDABLE_ID = "appendable";
    const std::string ANNOTATION_MUTABLE_ID = "mutable";
    const std::string ANNOTATION_NESTED_ID = "nested";
    const std::string ANNOTATION_OPTIONAL_ID = "optional";
    const std::string ANNOTATION_MUST_UNDERSTAND_ID = "must_understand";
    const std::string ANNOTATION_NON_SERIALIZED_ID = "non_serialized";
    const std::string ANNOTATION_BIT_BOUND_ID = "bit_bound";
    const std::string ANNOTATION_DEFAULT_ID = "default";
    const std::string ANNOTATION_DEFAULT_LITERAL_ID = "default_literal";
    const std::string ANNOTATION_VALUE_ID = "value";
    const std::string ANNOTATION_POSITION_ID = "position";

//enum class TypeKind
//{
//    NO_TYPE = 0, // sentinel indicating "null" value
//    PRIMITIVE_TYPE = 0x4000,
//    CONSTRUCTED_TYPE = 0x8000,
//    COLLECTION_TYPE = 0x0200,
//    AGGREGATION_TYPE = 0x0100,
//    ANNOTATION_TYPE = 0x0080,
//
//    BOOLEAN_TYPE = PRIMITIVE_TYPE | 0x0001,
//    UINT_8_TYPE = PRIMITIVE_TYPE | 0x0002,
//    INT_16_TYPE = PRIMITIVE_TYPE | 0x0003,
//    UINT_16_TYPE = PRIMITIVE_TYPE | 0x0004,
//    INT_32_TYPE = PRIMITIVE_TYPE | 0x0005,
//    UINT_32_TYPE = PRIMITIVE_TYPE | 0x0006,
//    INT_64_TYPE = PRIMITIVE_TYPE | 0x0007,
//    UINT_64_TYPE = PRIMITIVE_TYPE | 0x0008,
//    FLOAT_32_TYPE = PRIMITIVE_TYPE | 0x0009,
//    FLOAT_64_TYPE = PRIMITIVE_TYPE | 0x000A,
//    FLOAT_128_TYPE = PRIMITIVE_TYPE | 0x000B,
//    CHAR_8_TYPE = PRIMITIVE_TYPE | 0x000C,
//    CHAR_32_TYPE = PRIMITIVE_TYPE | 0x000D,
//
//    ENUMERATION_TYPE = CONSTRUCTED_TYPE | 0x0001,
//    BITSET_TYPE = CONSTRUCTED_TYPE | 0x0002,
//    ALIAS_TYPE = CONSTRUCTED_TYPE | 0x0003,
//
//    ARRAY_TYPE = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0004,
//    SEQUENCE_TYPE = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0005,
//    STRING_TYPE = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0006,
//    MAP_TYPE = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0007,
//
//    UNION_TYPE = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x0008,
//    STRUCTURE_TYPE = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x0009,
//    UNION_FWD_DECL_TYPE = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x000A,
//    STRUCTURE_FWD_DECL_TYPE = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x000B
//};

} //namespace xtypes
} //namespace dds

#endif