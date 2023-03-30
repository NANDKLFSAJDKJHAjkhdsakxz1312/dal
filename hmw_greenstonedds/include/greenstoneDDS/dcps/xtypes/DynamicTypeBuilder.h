#ifndef __DYNAMIC_TYPE_BUILDER_H__
#define __DYNAMIC_TYPE_BUILDER_H__

#include <map>
#include <vector>
#include <string>
#include <memory>

#include "TypeDefs.h"
#include "TypeKind.h"
#include "AnnotationDefs.h"
#include "AnnotationDescriptor.h"

namespace dds {
namespace xtypes {

class AnnotationDescriptor;
class TypeDescriptor;
class MemberDescriptor;
class DynamicType;
class DynamicTypeMember;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class GS_DDS4CPP_API DynamicTypeBuilder
{
	friend class DynamicType;
	friend class DynamicTypeBuilderFactory;
	friend class DynamicDataFactory;
	friend class TypeObjectFactory;

public:
	DynamicTypeBuilder(const DynamicTypeBuilder* builder);

	ReturnCode_t add_empty_member(uint32_t index, const std::string& name);
	
	ReturnCode_t add_member(MemberId id, const std::string& name, DynamicType_ptr type = nullptr);

	ReturnCode_t add_member(MemberId id, const std::string& name, DynamicTypeBuilder* type = nullptr);

	MemberId get_member_id_by_name(const std::string name) const;

	ReturnCode_t set_name(const std::string& name);

	DynamicType_ptr build();
	
	DynamicTypeBuilder();

	DynamicTypeBuilder(const TypeDescriptor* descriptor);

	virtual ~DynamicTypeBuilder();

	ReturnCode_t apply_annotation(AnnotationDescriptor& descriptor);

	ReturnCode_t apply_annotation(
            const std::string& annotation_name,
            const std::string& key,
            const std::string& value);

    ReturnCode_t apply_annotation_to_member(
            MemberId id,
            AnnotationDescriptor& descriptor);

    ReturnCode_t apply_annotation_to_member(
            MemberId id,
            const std::string& annotation_name,
            const std::string& key,
            const std::string& value);

protected:
	ReturnCode_t copy_from_builder(const DynamicTypeBuilder* other);

	ReturnCode_t add_member(const MemberDescriptor* descriptor);

	bool exists_member_by_name(const std::string& name) const;

	bool check_union_configuration(const MemberDescriptor* descriptor);
	
	ReturnCode_t get_all_members(std::map<MemberId, DynamicTypeMember*>& members);

	bool is_discriminator_type() const;

	inline const TypeDescriptor* get_type_descriptor() const
	{
		return descriptor_;
	}

	inline TypeKind get_kind() const
	{
		return kind_;
	}

	inline std::string get_name() const {
		return name_;
	}

	bool is_consistent() const;

	ReturnCode_t apply_annotation_to_member_internal(MemberId id, AnnotationDescriptor& descriptor);

    ReturnCode_t apply_annotation_to_member_internal(
		MemberId id,
		const std::string& annotation_name,
		const std::string& key,
		const std::string& value);

protected:

	TypeDescriptor* descriptor_;
	std::map<MemberId, DynamicTypeMember*> member_;				  // Aggregated members
	std::map<std::string, DynamicTypeMember*> member_by_name_;    // Uses the pointers from "member_by_id_".
	std::vector<AnnotationDescriptor*> annotation_;
	std::string name_;
	TypeKind kind_;
	uint32_t max_index_;
	MemberId current_member_id_;	
};
typedef DynamicTypeBuilder* DynamicTypeBuilder_ptr;
}
}
#endif

