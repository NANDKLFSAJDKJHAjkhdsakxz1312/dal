#ifndef __DYNAMIC_TYPE_BUILDER_FACTORY_H__
#define __DYNAMIC_TYPE_BUILDER_FACTORY_H__

#include <memory>
#include <string>
#include <vector>

#include "TypeDefs.h"
#include "TypeKind.h"
#include "AnnotationDefs.h"

namespace dds {
namespace xtypes {

class TypeDescriptor;
class TypeIdentifier;
class DynamicTypeBuilder;
class DynamicType;
class DynamicData;
class MemberDescriptor;
class TypeObject;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class GS_DDS4CPP_API DynamicTypeBuilderFactory
{
private:
	
	DynamicTypeBuilderFactory(){}

public:
	static DynamicTypeBuilderFactory* get_instance();

	static ReturnCode_t delete_instance();

	DynamicType_ptr create_type(
		const TypeDescriptor* descriptor,
		const std::string& name = "");

	DynamicType_ptr create_type(const DynamicTypeBuilder* other);

	DynamicType_ptr get_type(TypeKind  kind);

	ReturnCode_t delete_type(DynamicType* type);

	void create_type_object(
		const DynamicType_ptr type,
        TypeObject& object,
        bool complete = true,
		bool force = false);

	void create_type_object(
		const TypeDescriptor* descritptor, 
		TypeObject& object,
		const std::vector<MemberDescriptor*>* members, 
		bool complete = true,
		bool force = false);

	void build_string8_type_code(
		const TypeDescriptor* descriptor);

	void build_string16_type_code(
		const TypeDescriptor* descriptor);

    void build_struct_type_code(
            const TypeDescriptor* descriptor,
            TypeObject& object,
            const std::vector<MemberDescriptor*> members,
            bool complete = true);

	void build_enum_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		const std::vector<MemberDescriptor*> members,
		bool complete = true);

	void build_bitmask_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		const std::vector<MemberDescriptor*> members,
		bool complete = true);

	void build_bitset_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		const std::vector<MemberDescriptor*> members,
		bool complete = true);

	void build_sequence_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		bool complete = true);
	
	void build_array_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		bool complete = true);

	void build_map_type_code(
		const TypeDescriptor* descriptor,
		TypeObject& object,
		bool complete = true);

	DynamicTypeBuilder* create_one_builder(
        const TypeDescriptor* descriptor,
        const std::string& name = "");

	void build_type_identifier(
            const DynamicType_ptr type,
            TypeIdentifier& identifier,
            bool complete = true) const;

    void build_type_identifier(
            const TypeDescriptor* descriptor,
            TypeIdentifier& identifier,
            bool complete = true) const;

	DynamicTypeBuilder* create_struct_builder();

	DynamicTypeBuilder* create_enum_builder();

	DynamicTypeBuilder* create_bitmask_builder(uint32_t bound);

	DynamicTypeBuilder* create_bitset_builder();

	DynamicTypeBuilder* create_sequence_builder(
		const DynamicType_ptr type,
		uint32_t bound = MAX_ELEMENTS_COUNT);

	DynamicTypeBuilder* create_array_builder(
		const DynamicTypeBuilder* element_type,
		const std::vector<uint32_t>& bound);

	DynamicTypeBuilder* create_array_builder(
		const DynamicType_ptr type,
		const std::vector<uint32_t>& bound);

	DynamicTypeBuilder* create_map_builder(
		DynamicTypeBuilder* key_element_type,
		DynamicTypeBuilder* element_type,
		uint32_t bound = MAX_ELEMENTS_COUNT);

	DynamicTypeBuilder* create_map_builder(
		DynamicType_ptr key_type,
		DynamicType_ptr value_type,
		uint32_t bound = MAX_ELEMENTS_COUNT);

	DynamicTypeBuilder* create_int16_builder();

	DynamicTypeBuilder* create_uint16_builder();

	DynamicTypeBuilder* create_int32_builder();

	DynamicTypeBuilder* create_uint32_builder();

	DynamicTypeBuilder* create_int64_builder();

	DynamicTypeBuilder* create_uint64_builder();

	DynamicTypeBuilder* create_float32_builder();

	DynamicTypeBuilder* create_float64_builder();

	DynamicTypeBuilder* create_float128_builder();

	DynamicTypeBuilder* create_char8_builder();

	DynamicTypeBuilder* create_char16_builder();

	DynamicTypeBuilder* create_bool_builder();

	DynamicTypeBuilder* create_byte_builder();

	DynamicTypeBuilder* create_string_builder(uint32_t bound = MAX_STRING_LENGTH);

	DynamicTypeBuilder* create_wstring_builder(uint32_t bound = MAX_STRING_LENGTH);

	DynamicType_ptr get_primitive_type(TypeKind kind);

	DynamicType_ptr create_int32_type();

	DynamicType_ptr create_int8_type();

	DynamicType_ptr create_uint8_type();
	
	DynamicType_ptr create_uint32_type();

	DynamicType_ptr create_int16_type();

	DynamicType_ptr create_uint16_type();

	DynamicType_ptr create_int64_type();

	DynamicType_ptr create_uint64_type();

	DynamicType_ptr create_float32_type();

	DynamicType_ptr create_float64_type();

	DynamicType_ptr create_float128_type();

	DynamicType_ptr create_char8_type();

	DynamicType_ptr create_char16_type();

	DynamicType_ptr create_bool_type();

	DynamicType_ptr create_byte_type();

	DynamicType_ptr create_string_type(uint32_t bound = MAX_STRING_LENGTH);

	DynamicType_ptr create_wstring_type(uint32_t bound = MAX_STRING_LENGTH);

	DynamicType_ptr create_alias_type(
		DynamicType_ptr base_type,
		const std::string& name);

	DynamicType_ptr create_alias_type(
		DynamicTypeBuilder* base_type,
		const std::string& name);

	~DynamicTypeBuilderFactory();

	DynamicType_ptr create_annotation_primitive(const std::string& name);
	
	void apply_type_annotations(
        AppliedAnnotationSeq& annotations,
        const TypeDescriptor* descriptor) const;

private:

	void add_to_builder_list(std::shared_ptr<DynamicTypeBuilder> pBuilder);

	std::vector<std::shared_ptr<DynamicTypeBuilder>> builders_list_;
};

}
}

#endif

