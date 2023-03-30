#ifndef __MEMBER_DESCRIPTOR_H__
#define __MEMBER_DESCRIPTOR_H__

#include <cstdint>
#include <vector>
#include <string>
#include <memory>

#include "TypeDefs.h"
#include "TypeKind.h"

namespace dds {
namespace xtypes {

class DynamicType;
class AnnotationDescriptor;

class MemberDescriptor
{
    friend class DynamicData;
    friend class DynamicTypeBuilderFactory;
    friend class DynamicTypeMember;
public:
    MemberDescriptor();

    MemberDescriptor(
        uint32_t index,
        const std::string& name);

    MemberDescriptor(
        MemberId id,
        const std::string& name,
        std::shared_ptr<DynamicType> type_);

    MemberDescriptor(
        MemberId id,
        const std::string& name,
        std::shared_ptr<DynamicType> type_,
        const std::string& defaultValue);

    MemberDescriptor(
        MemberId id,
        const std::string& name,
        std::shared_ptr<DynamicType> type_,
        const std::string& defaultValue,
        const std::vector<uint64_t>& unionLabels,
        bool isDefaultLabel);

    MemberDescriptor(const MemberDescriptor* descriptor);

    virtual ~MemberDescriptor();

    ReturnCode_t copy_from(const MemberDescriptor* other);

    bool equals(const MemberDescriptor* other) const;

    bool is_consistent(TypeKind parentKind) const;

    bool check_union_labels(const std::vector<uint64_t>& labels) const;

    inline void set_id(MemberId id) {
        id_ = id;
    }

    inline MemberId get_id() const {
        return id_;
    }

    inline void set_index(uint32_t index) {
        index_ = index;
    }

    inline uint32_t get_index() const {
        return index_;
    }

    inline void set_name(const std::string& name) {
        name_ = name;
    }

    inline std::string get_name() const {
        return name_;
    }

    inline void set_type(std::shared_ptr<DynamicType> type) {
        type_ = type;
    }

    inline std::shared_ptr<DynamicType> get_type() const
    {
        return type_;
    }
    
    TypeKind get_kind() const;

    inline bool is_default_union_value() const {
        return default_label_;
    }

    inline std::vector<uint64_t> get_union_labels() const {
        return labels_;
    }

    inline std::string get_default_value() const {
        return default_value_; 
    }

    bool annotation_is_key() const;

    bool annotation_get_key() const;

    AnnotationDescriptor* get_annotation(const std::string& name) const;
    
    ReturnCode_t apply_annotation(
        AnnotationDescriptor& descriptor);
    
    ReturnCode_t apply_annotation(
        const std::string& annotation_name,
        const std::string& key,
        const std::string& value);

    void annotation_set_position(uint16_t position);

protected:
    std::string name_;                                  // Name of the member
    MemberId id_;                                       // MemberId, it should be filled automatically when the member is added.
    std::shared_ptr<DynamicType> type_;                 // Member's Type.
    std::string default_value_;                         // Default value of the member in string.
    uint32_t index_;                                    // Definition order of the member inside it's parent.
    std::vector<uint64_t> labels_;                      // Case Labels for unions.
    bool default_label_;                                // TRUE if it's the default option of a union.
    std::vector<AnnotationDescriptor*> annotation_;     // Annotations to apply
};

}
}

#endif

