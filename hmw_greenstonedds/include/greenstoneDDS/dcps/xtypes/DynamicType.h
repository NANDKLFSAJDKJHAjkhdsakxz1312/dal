#ifndef __DYNAMIC_TYPE__
#define __DYNAMIC_TYPE__

#include <map>
#include <vector>
#include <string>
#include <memory>

#include "TypeDefs.h"
#include "TypeKind.h"

namespace dds {
namespace xtypes {

class DynamicTypeBuilder;
class DynamicTypeMember;
class TypeDescriptor;
class AnnotationDescriptor;

class GS_DDS4CPP_API DynamicType
{
public:
    friend class TypeDescriptor;
    friend class DynamicTypeBuilder;
    friend class DynamicDataFactory;
    friend class DynamicData;

    DynamicType();

    DynamicType(const TypeDescriptor* descriptor);

    DynamicType(const DynamicTypeBuilder* other);

    virtual ~DynamicType();

    bool has_children() const;

    bool equals(const DynamicType* other) const;

    ReturnCode_t get_descriptor(TypeDescriptor* descriptor) const;

    const TypeDescriptor* get_type_descriptor() const
    {
        return descriptor_;
    }

    inline TypeKind get_kind() const
    {
        return kind_;
    }

    void set_name(const std::string& name);

    std::string get_name() const;

    bool exists_member_by_name(const std::string& name) const;

    bool is_discriminator_type() const;

    bool is_consistent() const { return true; }

    ReturnCode_t get_type_member_by_id(MemberId id, dds::xtypes::DynamicTypeMember& type_member); 

    ReturnCode_t get_all_members(std::map<MemberId, DynamicTypeMember*>& members);

    bool is_complex_kind() const;

    size_t get_size() const;

    uint32_t get_bounds(uint32_t index = 0) const;

    uint32_t get_bounds_size() const;

    uint32_t get_total_bounds() const;

    std::shared_ptr<DynamicType> get_element_type() const;

    std::shared_ptr<DynamicType> get_key_element_type() const;

    bool key_annotation() const;

    ReturnCode_t get_annotation(AnnotationDescriptor& descriptor, uint32_t idx);

    uint32_t get_annotation_count();

    ReturnCode_t apply_annotation(AnnotationDescriptor& descriptor);

    ReturnCode_t apply_annotation(
        const std::string& annotation_name,
        const std::string& key,
        const std::string& value);

    ReturnCode_t apply_annotation_to_member(MemberId id, AnnotationDescriptor& descriptor);

    ReturnCode_t apply_annotation_to_member(
        MemberId id,
        const std::string& annotation_name,
        const std::string& key,
        const std::string& value);
    
    bool isWithKey();
    
private:
    void clear();

protected:

    std::shared_ptr<DynamicType> get_base_type() const;

    std::shared_ptr<DynamicType> get_discriminator_type() const;

    std::shared_ptr<DynamicType> get_element_type_p() const;

    // std::shared_ptr<DynamicType> get_key_element_type() const;

    TypeDescriptor* descriptor_;
    std::map<MemberId, DynamicTypeMember*> member_;            // Aggregated members
    std::map<std::string, DynamicTypeMember*> member_by_name_; // Uses the pointers from "member_by_id_".
    std::vector<AnnotationDescriptor*> annotation_;
    std::string name_;
    TypeKind kind_;
    bool is_key_defined_;
};

typedef std::shared_ptr<DynamicType> DynamicType_ptr;

}
}
#endif

