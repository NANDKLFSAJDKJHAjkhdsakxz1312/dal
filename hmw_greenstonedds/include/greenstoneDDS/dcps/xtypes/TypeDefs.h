#ifndef __TYPE_DEFS_H__
#define __TYPE_DEFS_H__

#include <cstdint>
#include <array>
#include <vector>
#include <string>
#include <bitset>
#include <locale>
#include <stdexcept>

#include "rtps/DdsCdr.h"

enum class ReturnCode_t : uint32_t
{
    RETCODE_OK = 0,
    RETCODE_ERROR = 1,
    RETCODE_UNSUPPORTED = 2,
    RETCODE_BAD_PARAMETER = 3,
    RETCODE_PRECONDITION_NOT_MET = 4,
    RETCODE_OUT_OF_RESOURCES = 5,
    RETCODE_NOT_ENABLED = 6,
    RETCODE_IMMUTABLE_POLICY = 7,
    RETCODE_INCONSISTENT_POLICY = 8,
    RETCODE_ALREADY_DELETED = 9,
    RETCODE_TIMEOUT = 10,
    RETCODE_NO_DATA = 11,
    RETCODE_ILLEGAL_OPERATION = 12
};

typedef uint32_t MemberId;

#define MEMBER_ID_INVALID 0X0FFFFFFF

#define INDEX_INVALID UINT32_MAX

#define MAX_STRING_LENGTH 255

#define MAX_BITMASK_LENGTH 64

#define MAX_ELEMENTS_COUNT 100

#define BOUND_UNLIMITED 0

using octet = unsigned char;

typedef octet EquivalenceKind;
const octet EK_MINIMAL = 0xF1; // 0x1111 0001
const octet EK_COMPLETE = 0xF2; // 0x1111 0010
const octet EK_BOTH = 0xF3; // 0x1111 0011

// The name of some element (e.g. type, type member, module)
// Valid characters are alphanumeric plus the "_" cannot start with digit
const long MEMBER_NAME_MAX_LENGTH = 256;
typedef std::string MemberName;

// Qualified type name includes the name of containing modules
// using "::" as separator. No leading "::". E.g. "MyModule::MyType"
const long TYPE_NAME_MAX_LENGTH = 256;
typedef std::string QualifiedTypeName;

// Every type has an ID. Those of the primitive types are pre-defined.
typedef octet PrimitiveTypeId;

// First 4 bytes of MD5 of of a member name converted to bytes
// using UTF-8 encoding and without a 'nul' terminator.
// Example: the member name "color" has NameHash {0x70, 0xDD, 0xA5, 0xDF}
typedef std::array<uint8_t, 4> NameHash;

// Long Bound of a collection type
typedef unsigned int LBound;
typedef std::vector<LBound> LBoundSeq;
const LBound INVALID_LBOUND = 0;

// Short Bound of a collection type
typedef octet SBound;
typedef std::vector<SBound> SBoundSeq;
const SBound INVALID_SBOUND = 0;

const octet TI_STRING8_SMALL = 0x70;
const octet TI_STRING8_LARGE = 0x71;
const octet TI_STRING16_SMALL = 0x72;
const octet TI_STRING16_LARGE = 0x73;
const octet TI_PLAIN_SEQUENCE_SMALL = 0x80;
const octet TI_PLAIN_SEQUENCE_LARGE = 0x81;
const octet TI_PLAIN_ARRAY_SMALL = 0x90;
const octet TI_PLAIN_ARRAY_LARGE = 0x91;
const octet TI_PLAIN_MAP_SMALL = 0xA0;
const octet TI_PLAIN_MAP_LARGE = 0xA1;
const octet TI_STRONGLY_CONNECTED_COMPONENT = 0xB0;

typedef octet TypeIdentiferKind;


template<typename ochar, typename ichar>
std::basic_string<ochar> string_convert(
    const ichar* pbeg,
    const ichar* pend)
{
    using namespace std;
    using ostring = std::basic_string<ochar>;

    locale loc;
    auto& conv_facet = use_facet<codecvt<ochar, ichar, mbstate_t>>(loc);

    const unsigned int buffer_size = 256;
    ochar buffer[buffer_size];

    mbstate_t mb;
    const ichar* from_next;
    ochar* to_next;
    ostring output;

    bool processing = true;
    from_next = pbeg;
    // iterate if buffer gets filled
    while (processing)
    {
        codecvt_base::result res =
            conv_facet.in(mb, from_next, pend, from_next, buffer, buffer + buffer_size, to_next);

        switch (res)
        {
        case codecvt_base::ok:
            // we are done
            processing = false;
            // append the contents remember
            output.append(buffer, to_next - buffer);
            break;

        case codecvt_base::partial:
            // insert current buffer content
            output.append(buffer, buffer_size);
            break;

        case codecvt_base::error:
            throw std::range_error("encountered a character that could not be converted");

        case codecvt_base::noconv:
            // plainly return a copy if ichar == ochar
            return ostring(
                reinterpret_cast<const ochar*>(pbeg),
                reinterpret_cast<const ochar*>(pend));
        }
    }

    return output;
}

inline std::wstring wstring_from_bytes(
    const std::string& str)
{
    const char* pbeg = str.c_str();
    return string_convert<wchar_t>(pbeg, pbeg + str.size());
}

inline std::string wstring_to_bytes(
    const std::wstring& str)
{
    const wchar_t* pbeg = str.c_str();
    return string_convert<char>(pbeg, pbeg + str.size());
}

#endif