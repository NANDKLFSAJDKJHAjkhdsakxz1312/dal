#ifndef __ANNOTATION_DEFS_H__
#define __ANNOTATION_DEFS_H__

#include "gs_dds_def.h"
#include "TypeKind.h"
#include "TypeDefs.h"
#include "TypeIdentifier.h"

#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>

namespace dds{
namespace xtypes{

class ExtendedAnnotationParameterValue
{
public:
    ExtendedAnnotationParameterValue();
    ~ExtendedAnnotationParameterValue();
    ExtendedAnnotationParameterValue(const ExtendedAnnotationParameterValue& x);
    ExtendedAnnotationParameterValue(ExtendedAnnotationParameterValue&& x);
    ExtendedAnnotationParameterValue& operator=(const ExtendedAnnotationParameterValue& x);
    ExtendedAnnotationParameterValue& operator=(ExtendedAnnotationParameterValue&& x);
    void serialize(DdsCdr& cdr) const;
    void deserialize(DdsCdr& cdr);
    static size_t getKeyMaxCdrSerializedSize(size_t current_alignment = 0);
    static bool isKeyDefined();
    void serializeKey(DdsCdr& cdr) const;
    bool operator==(const ExtendedAnnotationParameterValue& other) const;
private:
};


class AnnotationParameterValue
{
public:

    AnnotationParameterValue();

    ~AnnotationParameterValue();

    AnnotationParameterValue(const AnnotationParameterValue& x);

    AnnotationParameterValue(AnnotationParameterValue&& x);

    AnnotationParameterValue& operator=(const AnnotationParameterValue& x);

    AnnotationParameterValue& operator=(AnnotationParameterValue&& x);

    void set_d(octet __d);

    octet get_d() const;

    octet& get_d();

    void set_boolean_value(
        bool _boolean_value);

    bool get_boolean_value() const;

    bool& get_boolean_value();

    void set_byte_value(uint8_t _byte_value);

    uint8_t get_byte_value() const;

    uint8_t& get_byte_value();
  
    void set_int16_value(int16_t _int16_value);

    int16_t get_int16_value() const;

    int16_t& get_int16_value();

    void set_uint_16_value(uint16_t _uint_16_value);

    uint16_t get_uint_16_value() const;

    uint16_t& get_uint_16_value();

    void set_int32_value(int32_t _int32_value);

    int32_t get_int32_value() const;

    int32_t& get_int32_value();

    void set_uint32_value(uint32_t _uint32_value);

    uint32_t get_uint32_value() const;

    uint32_t& get_uint32_value();
 
    void set_int64_value(int64_t _int64_value);

    int64_t get_int64_value() const;

    int64_t& get_int64_value();

    void set_uint64_value(uint64_t _uint64_value);

    uint64_t get_uint64_value() const;

    uint64_t& get_uint64_value();

    void set_float32_value(float _float32_value);

    float get_float32_value() const;

    float& get_float32_value();

    void set_float64_value(double _float64_value);

    double get_float64_value() const;

    double& get_float64_value();

    void set_float128_value(long double _float128_value);

    long double get_float128_value() const;

    long double& get_float128_value();

    void set_char_value(char _char_value);

    char get_char_value() const;

    char& get_char_value();

    void set_wchar_value(wchar_t _wchar_value);

    wchar_t get_wchar_value() const;

    wchar_t& get_wchar_value();

    void set_enumerated_value(int32_t _enumerated_value);

    int32_t get_enumerated_value() const;

    int32_t& get_enumerated_value();

    void set_string8_value(const std::string& _string8_value);

    void set_string8_value(std::string&& _string8_value);

    const std::string& get_string8_value() const;

    std::string& get_string8_value();

    void set_string16_value(const std::wstring& _string16_value);

    void set_string16_value(std::wstring&& _string16_value);

    const std::wstring& get_string16_value() const;

    std::wstring& get_string16_value();

    void set_extended_value(const ExtendedAnnotationParameterValue& _extended_value);

    void set_extended_value(ExtendedAnnotationParameterValue&& _extended_value);

    const ExtendedAnnotationParameterValue& get_extended_value() const;

    ExtendedAnnotationParameterValue& get_extended_value();

    bool operator==(const AnnotationParameterValue& other) const;

    static bool isKeyDefined();

    inline std::string to_string() const
    {
        switch (d_){        
        case TK_BOOLEAN:
            return (boolean_value_) ? "true" : "false";
        case TK_BYTE:
            return std::to_string(byte_value_);
        case TK_INT16:
            return std::to_string(int16_value_);
        case TK_UINT16:
            return std::to_string(uint16_value_);
        case TK_INT32:
            return std::to_string(int32_value_);
        case TK_UINT32:
            return std::to_string(uint32_value_);
        case TK_INT64:
            return std::to_string(int64_value_);
        case TK_UINT64:
            return std::to_string(uint64_value_);
        case TK_FLOAT32:
            return std::to_string(float32_value_);
        case TK_FLOAT64:
            return std::to_string(float64_value_);
        case TK_FLOAT128:
            return std::to_string(float128_value_);
        case TK_CHAR8:
            return std::to_string(char_value_);
        case TK_CHAR16:
            return std::to_string(wchar_value_);
        case TK_ENUM:
            return std::to_string(enumerated_value_);
        case TK_STRING16:
        {
            return wstring_to_bytes(string16_value_);
        }
        case TK_STRING8:
        case TK_NONE: // Cheat!
            return string8_value_;
        default:
            return "";
        }
    }

    inline void from_string(const std::string& value)
    {
        switch (d_)
        {
            case TK_BOOLEAN:
            {
                std::string val_ = value;
                std::transform(val_.begin(), val_.end(), val_.begin(),
                    [](unsigned char c)
                    {
                        return static_cast<char>(std::tolower(c));
                    });
                set_boolean_value(val_.compare("0") != 0 || val_.compare(CONST_TRUE) == 0);
            }
            break;
            case TK_BYTE:
            {
                set_byte_value(static_cast<uint8_t>(std::stoul(value)));
            }
            break;
            case TK_INT16:
            {
                set_int16_value(static_cast<int16_t>(std::stoi(value)));
            }
            break;
            case TK_INT32:
            {
                set_int32_value(static_cast<int32_t>(std::stoi(value)));
            }
            break;
            case TK_INT64:
            {
                set_int64_value(static_cast<int64_t>(std::stoll(value)));
            }
            break;
            case TK_UINT16:
            {
                set_uint_16_value(static_cast<uint16_t>(std::stoul(value)));
            }
            break;
            case TK_UINT32:
            {
                set_uint32_value(static_cast<uint32_t>(std::stoul(value)));
            }
            break;
            case TK_UINT64:
            {
                set_uint64_value(static_cast<uint64_t>(std::stoull(value)));
            }
            break;
            case TK_FLOAT32:
            {
                set_float32_value(std::stof(value));
            }
            break;
            case TK_FLOAT64:
            {
                set_float64_value(std::stod(value));
            }
            break;
            case TK_FLOAT128:
            {
                set_float128_value(std::stold(value));
            }
            break;
            case TK_CHAR8:
            {
                set_char_value(value.c_str()[0]);
            }
            break;
            case TK_CHAR16:
            {
                set_wchar_value(wstring_from_bytes(value).c_str()[0]);
            }
            break;
            case TK_STRING8:
            case TK_NONE: // Cheat!
            {
                set_string8_value(value);
            }
            break;
            case TK_STRING16:
            {
                set_string16_value(wstring_from_bytes(value));
            }
            break;
            case TK_ENUM:
            {
                set_enumerated_value(static_cast<int32_t>(std::stoul(value)));
            }
            break;
            default:
                break;
        }
    }
public:
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
private:
    octet d_;
    bool boolean_value_;
    uint8_t byte_value_;
    int16_t int16_value_;
    uint16_t uint16_value_;
    int32_t int32_value_;
    uint32_t uint32_value_;
    int64_t int64_value_;
    uint64_t uint64_value_;
    float float32_value_;
    double float64_value_;
    long double float128_value_;
    char char_value_;
    wchar_t wchar_value_;
    int32_t enumerated_value_;
    std::string string8_value_;
    std::wstring string16_value_;
    ExtendedAnnotationParameterValue extended_value_;
};

class AppliedAnnotationParameter
{
public:

    AppliedAnnotationParameter();

    ~AppliedAnnotationParameter();

    AppliedAnnotationParameter(const AppliedAnnotationParameter& x);

    AppliedAnnotationParameter(AppliedAnnotationParameter&& x);

    AppliedAnnotationParameter& operator =(const AppliedAnnotationParameter& x);

    AppliedAnnotationParameter& operator =(AppliedAnnotationParameter&& x);

    inline void set_paramname_hash(const NameHash& _paramname_hash)
    {
        paramname_hash_ = _paramname_hash;
    }

    inline void set_paramname_hash(NameHash&& _paramname_hash)
    {
        paramname_hash_ = std::move(_paramname_hash);
    }

    inline const NameHash& get_paramname_hash() const
    {
        return paramname_hash_;
    }

    inline NameHash& get_paramname_hash()
    {
        return paramname_hash_;
    }

    inline void set_value(const AnnotationParameterValue& _value)
    {
        value_ = _value;
    }

    inline void set_value(AnnotationParameterValue&& _value)
    {
        value_ = std::move(_value);
    }


    inline const AnnotationParameterValue& get_value() const
    {
        return value_;
    }

    inline AnnotationParameterValue& get_value()
    {
        return value_;
    }
 
    bool operator==(
        const AppliedAnnotationParameter& other) const;
public:
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
    static bool isKeyDefined();
    void serializeKey(DdsCdr& cdr) const;
private:
    NameHash paramname_hash_;
    AnnotationParameterValue value_;
};

typedef std::vector<AppliedAnnotationParameter> AppliedAnnotationParameterSeq;;

class AppliedAnnotation
{
public:

    AppliedAnnotation();

    ~AppliedAnnotation();

    AppliedAnnotation(const AppliedAnnotation& x);

    AppliedAnnotation(AppliedAnnotation&& x);

    AppliedAnnotation& operator=(const AppliedAnnotation& x);

    AppliedAnnotation& operator=(AppliedAnnotation&& x);

    inline void set_annotation_typeid(const TypeIdentifier& _annotation_typeid)
    {
        annotation_typeid_ = _annotation_typeid;
    }

    inline void set_annotation_typeid(TypeIdentifier&& _annotation_typeid)
    {
        annotation_typeid_ = std::move(_annotation_typeid);
    }

    inline const TypeIdentifier& get_annotation_typeid() const
    {
        return annotation_typeid_;
    }

    inline TypeIdentifier& get_annotation_typeid()
    {
        return annotation_typeid_;
    }

    inline void set_param_seq(const AppliedAnnotationParameterSeq& _paraseq)
    {
        param_seq_ = _paraseq;
    }

    inline void set_param_seq(AppliedAnnotationParameterSeq&& _paraseq)
    {
        param_seq_ = _paraseq;
    }

    inline const AppliedAnnotationParameterSeq& get_param_seq() const
    {
        return param_seq_;
    }

    inline AppliedAnnotationParameterSeq& get_param_seq()
    {
        return param_seq_;
    }

    bool operator==(const AppliedAnnotation& other) const;

    static bool isKeyDefined();
public:
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
    void serializeKey(DdsCdr& cdr) const;
private:
    TypeIdentifier annotation_typeid_;
    AppliedAnnotationParameterSeq param_seq_;
};

// Sorted by AppliedAnnotation.annotation_typeid
typedef std::vector<AppliedAnnotation> AppliedAnnotationSeq;

class AppliedVerbatimAnnotation
{
public:

    AppliedVerbatimAnnotation();

    ~AppliedVerbatimAnnotation();
    
    AppliedVerbatimAnnotation(const AppliedVerbatimAnnotation& x);
    
    AppliedVerbatimAnnotation(AppliedVerbatimAnnotation&& x);
    
    AppliedVerbatimAnnotation& operator=(const AppliedVerbatimAnnotation& x);
    
    AppliedVerbatimAnnotation& operator=(AppliedVerbatimAnnotation&& x);

    inline void set_placement(const std::string& _placement)
    {
        placement_ = _placement;
    }

    inline void set_placement(std::string&& _placement)
    {
        placement_ = std::move(_placement);
    }

    inline const std::string& get_placement() const
    {
        return placement_;
    }

    inline std::string& get_placement()
    {
        return placement_;
    }

    inline void set_language(const std::string& _language)
    {
        language_ = _language;
    }

    inline void set_language(std::string&& _language)
    {
        language_ = std::move(_language);
    }

    inline const std::string& get_language() const
    {
        return language_;
    }

    inline std::string& get_language()
    {
        return language_;
    }

    inline void set_text(const std::string& _text)
    {
        text_ = _text;
    }

    inline void set_text(std::string&& _text)
    {
        text_ = std::move(_text);
    }

    inline const std::string& get_text() const
    {
        return text_;
    }

    inline std::string& get_text()
    {
        return text_;
    } 

    bool operator==(const AppliedVerbatimAnnotation& other) const;

    static bool isKeyDefined();
public:
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
    void serializeKey(DdsCdr& cdr) const;
private:
    std::string placement_;
    std::string language_;
    std::string text_;
};

class AppliedBuiltinMemberAnnotations
{
public:

    AppliedBuiltinMemberAnnotations();

    ~AppliedBuiltinMemberAnnotations();

    AppliedBuiltinMemberAnnotations(const AppliedBuiltinMemberAnnotations& x);

    AppliedBuiltinMemberAnnotations(AppliedBuiltinMemberAnnotations&& x);

    AppliedBuiltinMemberAnnotations& operator=(const AppliedBuiltinMemberAnnotations& x);

    AppliedBuiltinMemberAnnotations& operator=(AppliedBuiltinMemberAnnotations&& x);

    inline void set_unit(const std::string& _unit)
    {
        unit_ = _unit;
    }

    inline void set_unit(std::string&& _unit)
    {
        unit_ = std::move(_unit);
    }

    inline const std::string& get_unit() const
    {
        return unit_;
    }

    inline std::string& get_unit()
    {
        return unit_;
    }

    inline void set_min(const AnnotationParameterValue& _min)
    {
        min_ = _min;
    }

    inline void set_min(AnnotationParameterValue&& _min)
    {
        min_ = std::move(_min);
    }

    inline const AnnotationParameterValue& get_min() const
    {
        return min_;
    }

    inline AnnotationParameterValue& get_min()
    {
        return min_;
    }

    inline void set_max(const AnnotationParameterValue& _max)
    {
        max_ = _max;
    }

    inline void set_max(AnnotationParameterValue&& _max)
    {
        max_ = std::move(_max);
    }

    inline const AnnotationParameterValue& get_max() const
    {
        return max_;
    }

    inline AnnotationParameterValue& get_max()
    {
        return max_;
    }

    inline void set_hash_id(const std::string& _hash_id)
    {
        hash_id_ = _hash_id;
    }

    inline void set_hash_id(std::string&& _hash_id)
    {
        hash_id_ = std::move(_hash_id);
    }

    inline const std::string& get_hash_id() const
    {
        return hash_id_;
    }

    inline std::string& get_hash_id()
    {
        return hash_id_;
    }

    bool operator==(const AppliedBuiltinMemberAnnotations& other) const;

    static bool isKeyDefined();

public:
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
    void serializeKey(DdsCdr& cdr) const;
private:
    std::string unit_;
    AnnotationParameterValue min_;
    AnnotationParameterValue max_;
    std::string hash_id_;
};

}
}

#endif



