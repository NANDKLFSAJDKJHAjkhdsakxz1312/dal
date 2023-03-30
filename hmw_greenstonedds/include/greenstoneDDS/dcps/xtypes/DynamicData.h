#ifndef __DYNAMIC_DATA_H__
#define __DYNAMIC_DATA_H__

#include <map>
#include <vector>
#include <memory>

#include "TypeDefs.h"
#include "TypeKind.h"

namespace dds {
namespace xtypes {

class DynamicType;
class MemberDescriptor;
class DynamicTypeMember;

class DynamicType;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class GS_DDS4CPP_API DynamicData
{
    friend class DynamicDataFactory;
public:
    ReturnCode_t get_descriptor(
        MemberDescriptor& value,
        MemberId id);

    ReturnCode_t set_descriptor(
        MemberId id,
        const MemberDescriptor* value);

    ReturnCode_t clear_all_values();

    ReturnCode_t clear_nonkey_values() { return ReturnCode_t::RETCODE_OK; }

    ReturnCode_t clear_value(MemberId id) { return ReturnCode_t::RETCODE_OK; }

    bool equals(const DynamicData* other) const;

    TypeKind get_kind() const;

    uint32_t get_item_count() const;

    std::string get_name();

    void set_type_name(const std::string& name);

    MemberId get_member_id_by_name(const std::string& name) const;

    MemberId get_member_id_at_index(uint32_t index) const;

    DynamicData* loan_value(MemberId id);

    ReturnCode_t return_loaned_value(const DynamicData* value);

    ReturnCode_t clear_data();

    ReturnCode_t get_int32_value(
        int32_t& value,
        MemberId id) const;

    ReturnCode_t set_int32_value(
        int32_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_uint32_value(
        uint32_t& value,
        MemberId id) const;

    ReturnCode_t set_uint32_value(
        uint32_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_int16_value(
        int16_t& value,
        MemberId id) const;

    ReturnCode_t set_int16_value(
        int16_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_uint16_value(
        uint16_t& value,
        MemberId id) const;

    ReturnCode_t set_uint16_value(
        uint16_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_int64_value(
        int64_t& value,
        MemberId id) const;

    ReturnCode_t set_int64_value(
        int64_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_uint64_value(
        uint64_t& value,
        MemberId id) const;

    ReturnCode_t set_uint64_value(
        uint64_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_float32_value(
        float& value,
        MemberId id) const;

    ReturnCode_t set_float32_value(
        float value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_float64_value(
        double& value,
        MemberId id) const;

    ReturnCode_t set_float64_value(
        double value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_float128_value(
        long double& value,
        MemberId id) const;

    ReturnCode_t set_float128_value(
        long double value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_char8_value(
        char& value,
        MemberId id) const;

    ReturnCode_t set_char8_value(
        char value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_char16_value(
        wchar_t& value,
        MemberId id) const;

    ReturnCode_t set_char16_value(
        wchar_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_byte_value(
        octet& value,
        MemberId id) const;

    ReturnCode_t set_byte_value(
        octet value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_int8_value(
        int8_t& value,
        MemberId id) const;

    ReturnCode_t set_int8_value(
        int8_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_uint8_value(
        uint8_t& value,
        MemberId id) const;

    ReturnCode_t set_uint8_value(
        uint8_t value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_bool_value(
        bool& value,
        MemberId id) const;

    ReturnCode_t set_bool_value(
        bool value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t set_bool_value(
        bool value,
        const std::string& name)
    {
        MemberId id = get_member_id_by_name(name);
        if (id != MEMBER_ID_INVALID)
        {
            return set_bool_value(value, id);
        }
        return ReturnCode_t::RETCODE_BAD_PARAMETER;
    }

    ReturnCode_t get_string_value(
        std::string& value,
        MemberId id) const;

    ReturnCode_t set_string_value(
        const std::string& value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_wstring_value(
        std::wstring& value,
        MemberId id) const;

    ReturnCode_t set_wstring_value(
        const std::wstring& value,
        MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_enum_value(
            std::string& value,
            MemberId id) const;

    ReturnCode_t set_enum_value(
            const std::string& value,
            MemberId id = MEMBER_ID_INVALID);
    
    ReturnCode_t get_enum_value(
            uint32_t& value,
            MemberId id) const;
    
    ReturnCode_t set_enum_value(
            const uint32_t& value,
            MemberId id = MEMBER_ID_INVALID);

    ReturnCode_t get_bitmask_value(
            uint64_t& value) const;

    uint64_t get_bitmask_value() const
    {
        uint64_t value;
        if (get_bitmask_value(value) != ReturnCode_t::RETCODE_OK)
        {
            throw ReturnCode_t::RETCODE_BAD_PARAMETER;
        }
        return value;
    }

    ReturnCode_t set_union_id(
            MemberId id);

    MemberId get_array_index(
        const std::vector<uint32_t>& position);

    ReturnCode_t insert_array_data(
            MemberId indexId);

    ReturnCode_t insert_sequence_data(
            MemberId& id);

    ReturnCode_t insert_int32_value(
        int32_t value,
        MemberId& outId);

    ReturnCode_t insert_map_data(
            const DynamicData* key,
            MemberId& outKeyId,
            MemberId& outValueId);

    ReturnCode_t insert_map_data(
            const DynamicData* key,
            DynamicData* value,
            MemberId& outKey,
            MemberId& outValue);

    ReturnCode_t insert_map_data(
            const DynamicData* key,
            const DynamicData* value,
            MemberId& outKey,
            MemberId& outValue);

    ReturnCode_t insert_map_data(
            const DynamicData* key,
            std::shared_ptr<DynamicData> value,
            MemberId& outKey,
            MemberId& outValue);

    ReturnCode_t remove_map_data(MemberId keyId);

    void sort_member_ids(MemberId startId);
public:
    void serialize_empty_data(
        const DynamicType_ptr pType,
        DdsCdr& cdr) const;
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
public:
    DynamicData();
    DynamicData(const DynamicData* pData);
    DynamicData(DynamicType_ptr pType);

    ~DynamicData();

    void add_value(
        TypeKind kind,
        MemberId id);

    void set_default_value(MemberId id);

    void create_members(DynamicType_ptr pType);

    void create_members(const DynamicData* pData);

    void clean();

    void clean_members();

    void* clone_value(
        MemberId id,
        TypeKind kind) const;

    bool compare_values(
        TypeKind kind,
        void* left,
        void* right) const;
    
    bool isKeySerializeByCdr() const;

    void serializeKey(DdsCdr& cdr) const;

    void serializeKey(char **buf, unsigned int *len);

    ReturnCode_t get_key_id_and_type(std::vector<std::pair<MemberId, TypeKind>>& id_and_type) const;

    ReturnCode_t get_key_id_and_type();

    ReturnCode_t get_type_member_by_id(MemberId id, DynamicTypeMember& type_member) const;

protected:
    DynamicType_ptr type_;
    std::map<MemberId, MemberDescriptor*> descriptors_;
    std::map<MemberId, void*> values_;
    std::vector<MemberId> loaned_values_;
    bool key_element_;
    DynamicData* default_array_value_;
    uint64_t union_label_;
    MemberId union_id_;
    DynamicData* union_discriminator_;
    uint64_t discriminator_value_;
    std::vector<std::pair<MemberId, TypeKind>> key_id_and_type_;
    SerializedPayloadHeader m_payloadHeader;
};

}
}

#endif

