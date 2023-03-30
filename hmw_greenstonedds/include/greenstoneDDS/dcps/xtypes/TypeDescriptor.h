#ifndef __TYPE_DESCRIPTOR_H__
#define __TYPE_DESCRIPTOR_H__

#include <cstdint>
#include <string>
#include <vector>
#include <memory>

#include "TypeDefs.h"
#include "TypeKind.h"
#include "AnnotationDescriptor.h"

namespace dds {
namespace xtypes {

class DynamicType;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class TypeDescriptor
{
    friend class DynamicTypeBuilderFactory;
    friend class TypeObjectFactory;
    friend class DynamicType;
    friend class AnnotationDescriptorFactory;
public:
    TypeDescriptor();

    TypeDescriptor(const TypeDescriptor* other);

    TypeDescriptor(
        const std::string& name,
        TypeKind kind);

    ~TypeDescriptor();

    ReturnCode_t copy_from(const TypeDescriptor* descriptor);

    bool equals(const TypeDescriptor* descriptor) const;

    bool is_consistent() const;

    TypeKind get_kind() const;

    inline void set_kind(TypeKind kind) {
        kind_ = kind;
    } 

    std::string get_name() const;

    inline void set_name(std::string name) {
        name_ = name;
    }

    DynamicType_ptr get_base_type() const;

    uint32_t get_bounds(uint32_t = 0) const;

    uint32_t get_bounds_size() const;

    uint32_t get_total_bounds() const;

    DynamicType_ptr get_element_type() const;

    DynamicType_ptr get_key_element_type() const;

    AnnotationDescriptor* get_annotation(const std::string& name) const;

    ReturnCode_t apply_annotation(AnnotationDescriptor& descriptor);

    ReturnCode_t apply_annotation(
        const std::string& annotation_name,
        const std::string& key,
        const std::string& value);

private:

    void clean();

protected:
    std::vector<AnnotationDescriptor*> annotation_;
    TypeKind kind_;
	std::vector<uint32_t> bound_;
	std::string name_;
    DynamicType_ptr base_type_;
    DynamicType_ptr discriminator_type_;
    DynamicType_ptr key_element_type_;
    DynamicType_ptr element_type_;
};

}
};
#endif 

