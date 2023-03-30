#ifndef __TYPE_IDENTIFIER_H__
#define __TYPE_IDENTIFIER_H__

#include <cstdint>
#include <array>
#include <string>
#include <vector>

#include "TypeDefs.h"
#include "TypeFlags.h"
#include "TypeIdentifierDefs.h"

namespace dds {
namespace xtypes {

class GS_DDS4CPP_API TypeIdentifier
{
public:

    TypeIdentifier();

    ~TypeIdentifier();

    TypeIdentifier(const TypeIdentifier& x);

    TypeIdentifier(TypeIdentifier&& x);

    TypeIdentifier& operator=(const TypeIdentifier& x);

    TypeIdentifier& operator=(TypeIdentifier&& x);

    void set_d(octet __d);

    octet get_d() const;

    octet& get_d();

    void set_string_sdefn(
        StringSTypeDefn _string_sdefn);

    const StringSTypeDefn& get_string_sdefn() const;

    StringSTypeDefn& get_string_sdefn();
        
    void set_string_ldefn(
        StringLTypeDefn _string_ldefn);

    const StringLTypeDefn& get_string_ldefn() const;

    StringLTypeDefn& get_string_ldefn();
        
    void set_seq_sdefn(
        PlainSequenceSElemDefn _seq_sdefn);

    const PlainSequenceSElemDefn& get_seq_sdefn() const;

    PlainSequenceSElemDefn& get_seq_sdefn();
        
    void set_seq_ldefn(
        PlainSequenceLElemDefn _seq_ldefn);

    const PlainSequenceLElemDefn& get_seq_ldefn() const;

    PlainSequenceLElemDefn& get_seq_ldefn();
        
    void set_array_sdefn(
        PlainArraySElemDefn _array_sdefn);

    const PlainArraySElemDefn& get_array_sdefn() const;

    PlainArraySElemDefn& get_array_sdefn();

    void set_array_ldefn(
        PlainArrayLElemDefn _array_ldefn);

    const PlainArrayLElemDefn& get_array_ldefn() const;

    PlainArrayLElemDefn& get_array_ldefn();
        
    void set_map_sdefn(
        PlainMapSTypeDefn _map_sdefn);

    const PlainMapSTypeDefn& get_map_sdefn() const;

    PlainMapSTypeDefn& get_map_sdefn();
        
    void set_map_ldefn(
        PlainMapLTypeDefn _map_ldefn);
        
    const PlainMapLTypeDefn& get_map_ldefn() const;

    PlainMapLTypeDefn& get_map_ldefn();
       
    void set_sc_component_id(
        StronglyConnectedComponentId _sc_component_id);
 
    StronglyConnectedComponentId get_sc_component_id() const;

    StronglyConnectedComponentId& get_sc_component_id();
        
    void set_equivalence_hash(
        EquivalenceHash _equivalence_hash);

    const octet* get_equivalence_hash() const;

    octet* get_equivalence_hash();
        
    void set_extended_defn(
        ExtendedTypeDefn _extended_defn);

    const ExtendedTypeDefn& get_extended_defn() const;

    ExtendedTypeDefn& get_extended_defn();

    bool operator==(
        const TypeIdentifier& other) const;

    std::string equivalence_hash_to_string() const;

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    octet d_;

    StringSTypeDefn string_sdefn_;
    StringLTypeDefn string_ldefn_;
    PlainSequenceSElemDefn seq_sdefn_;
    PlainSequenceLElemDefn seq_ldefn_;
    PlainArraySElemDefn array_sdefn_;
    PlainArrayLElemDefn array_ldefn_;
    PlainMapSTypeDefn map_sdefn_;
    PlainMapLTypeDefn map_ldefn_;
    StronglyConnectedComponentId sc_component_id_;
    EquivalenceHash equivalence_hash_;
    ExtendedTypeDefn extended_defn_;
};

typedef std::vector<TypeIdentifier> TypeIdentifierSeq;

}
}

#endif

