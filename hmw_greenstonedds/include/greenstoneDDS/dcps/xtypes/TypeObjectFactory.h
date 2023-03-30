#ifndef __TYPE_OBJECT_FACTORY_H__
#define __TYPE_OBJECT_FACTORY_H__

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>

#include "TypeDefs.h"
#include "TypeKind.h"
#include "TypeName.h"
#include "AnnotationDefs.h"
 
namespace dds {
namespace xtypes {

class TypeObject;
class TypeIdentifier;
class TypeInformation;
class TypeDescriptor;
class DynamicType;
class DynamicTypeBuilder;
typedef std::shared_ptr<DynamicType> DynamicType_ptr;

class GS_DDS4CPP_API TypeObjectFactory
{
public:

    dds::xtypes::TypeKind get_type_kind(const std::string& type_name) const;

    const std::string get_type_name(const TypeKind kind) const;

    const std::string get_type_name(const TypeIdentifier* identifier) const;

	static TypeObjectFactory* get_instance();

	static ReturnCode_t delete_instance();

    ~TypeObjectFactory();

    const TypeObject* get_type_object(
        const std::string& type_name, 
        bool complete = false) const;

    void add_type_object(
        const std::string& type_name,
        const TypeIdentifier* identifier,
        const TypeObject* object);

    const TypeIdentifier* get_type_identifier(const std::string& type_name, bool complete = false) const;

    const TypeIdentifier* get_type_identifier(const TypeIdentifier* identifier) const;

    const TypeIdentifier* try_get_complete(const TypeIdentifier* identifier) const;

    const TypeIdentifier* get_type_identifier_trying_complete(const std::string& type_name) const;

    const TypeIdentifier* get_stored_type_identifier(
        const TypeIdentifier* identifier) const;

    const TypeIdentifier* get_primitive_type_identifier(TypeKind kind) const;

    bool is_type_identifier_complete(
        const TypeIdentifier* identifier) const;
    
    void add_type_identifier(
        const std::string& type_name,
        const TypeIdentifier* identifier);

    const TypeInformation* get_type_information(const std::string& type_name) const;
 
    const TypeIdentifier* get_string_identifier(uint32_t bound, bool wide = false);

    const TypeIdentifier* get_sequence_identifier(
        const std::string& type_name, 
        uint32_t bound, 
        bool complete = false);

    const TypeIdentifier* get_array_identifier(
        const std::string& type_name,
        const std::vector<uint32_t>& bound,
        bool complete = false);

    const TypeIdentifier* get_map_identifier(
        const std::string& key_type_name,
        const std::string& value_type_name,
        uint32_t bound,
        bool complete = false);

    DynamicType_ptr build_dynamic_type(
        const std::string & type_name,
        const TypeIdentifier * id,
        const TypeObject *object
    ) const;

    std::string generate_name_and_store_type_identifier(const TypeIdentifier* identifier) const;

    void apply_member_annotations(
        DynamicTypeBuilder* parent_type_builder,
        MemberId member_id,
        const AppliedAnnotationSeq& annotations) const;

    std::string get_key_from_hash(
        const DynamicType_ptr annotation_descriptor_type,
        const NameHash& hash) const;

private:
    mutable std::recursive_mutex MutexIdentifiers_;
    mutable std::recursive_mutex MutexObjects_;
    mutable std::recursive_mutex MutexInformations_;

private:
    DynamicType_ptr build_dynamic_type(
            TypeDescriptor& descriptor,
            const TypeObject* object) const;
    
    const TypeObject* get_type_object(const TypeIdentifier* identifier) const;

    void fill_minimal_information(
        TypeInformation* info,
        const TypeIdentifier* ident) const;

    void fill_complete_information(
        TypeInformation* info,
        const TypeIdentifier* ident) const;

protected:
    TypeObjectFactory();
    
    mutable std::map<const std::string, const TypeIdentifier*> minimal_identifiers_;   
    std::map<const std::string, const TypeIdentifier*> complete_identifiers_; // Only EK_COMPLETE
    
    std::map<const TypeIdentifier*, const TypeObject*> minimal_objects_;      // EK_MINIMAL
    std::map<const TypeIdentifier*, const TypeObject*> complete_objects_;     // EK_COMPLETE

    std::vector<TypeIdentifier*> identifiers_created_;
    mutable std::map<const TypeIdentifier*, TypeInformation*> informations_;
    mutable std::vector<TypeInformation*> informations_created_;

    std::map<std::string, std::string> aliases_;
};

}
}
#endif

