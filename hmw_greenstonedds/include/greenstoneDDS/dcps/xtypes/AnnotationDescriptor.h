#ifndef __ANNOTATION_DESCRIPTOR_H__
#define __ANNOTATION_DESCRIPTOR_H__

#include <map>
#include <string>

#include "TypeDefs.h"
#include "DynamicType.h"
#include "gs_dds_def.h"

namespace dds {
namespace xtypes {

class DynamicType;

class GS_DDS4CPP_API AnnotationDescriptor
{
protected:
    friend class DynamicTypeBuilderFactory;
    friend class AnnotationDescriptorFactory;
    friend class DynamicTypeMember;
    friend class DynamicType;
    friend class DynamicData;
public:
    AnnotationDescriptor();
    ~AnnotationDescriptor();
    AnnotationDescriptor(const AnnotationDescriptor* descriptor);
    AnnotationDescriptor(std::shared_ptr<DynamicType> p_type);

    ReturnCode_t copy_from(const AnnotationDescriptor* other);
    bool equals(const AnnotationDescriptor*) const;
    bool is_consistent() const;
    bool key_annotation() const;

    ReturnCode_t get_value(std::string& value, const std::string& key);
    ReturnCode_t get_value(std::string& value);

    ReturnCode_t get_all_value(std::map<std::string, std::string>& value) const;

    ReturnCode_t set_value(const std::string& key, const std::string& value);

    void set_type(std::shared_ptr<DynamicType> type);

    const std::shared_ptr<DynamicType> type() const;

protected:
    std::shared_ptr<DynamicType> type_;
    std::map<std::string, std::string> value_;
};

}
}
#endif
