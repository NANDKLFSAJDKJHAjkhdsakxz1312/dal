#ifndef __DYNAMIC_TYPE_MEMBER_H__
#define __DYNAMIC_TYPE_MEMBER_H__

#include <vector>
#include <string>

#include "TypeDefs.h"
#include "MemberDescriptor.h"

namespace dds {
namespace xtypes {

class DynamicType;
class AnnotationDescriptor;
class MemberDescriptor;

class GS_DDS4CPP_API DynamicTypeMember
{
protected:
	friend class DynamicType;
public:
	DynamicTypeMember();

	DynamicTypeMember(const DynamicTypeMember* other);

	DynamicTypeMember(
		const MemberDescriptor* descriptor,
		MemberId id);

	~DynamicTypeMember();

	bool key_annotation() const;

	ReturnCode_t apply_annotation(AnnotationDescriptor& descriptor);

	ReturnCode_t apply_annotation(
        const std::string& annotation_name,
        const std::string& key,
        const std::string& value);

	ReturnCode_t get_annotation(AnnotationDescriptor& descriptor, uint32_t index);

	uint32_t get_annotation_count();

	MemberId get_id() const;

	std::string get_name() const;

	bool equals(const DynamicTypeMember*) const;

	bool is_default_union_value() const;

	std::vector<uint64_t> get_union_labels() const;

	inline void set_index(uint32_t index) {
		descriptor_.set_index(index);
	}

	inline uint32_t get_index() const {
		return descriptor_.get_index();
	}

	MemberDescriptor * get_descriptor() {
		return &descriptor_;
	}

	ReturnCode_t get_descriptor(std::shared_ptr<MemberDescriptor> descriptor) const;

	ReturnCode_t get_descriptor(MemberDescriptor* descriptor) const;

	void set_parent(DynamicType* parent);

	bool isWithKey() const;

protected:
	DynamicType* parent_;
	MemberDescriptor descriptor_;
	MemberId id_;
	std::vector<AnnotationDescriptor*> annotation_;
};

}
}

#endif

