#ifndef __TYPE_IDENTIFIER_DEFS_H__
#define __TYPE_IDENTIFIER_DEFS_H__

#include "TypeDefs.h"
#include "TypeFlags.h"
#include "TypeObjectHashId.h"

namespace dds {
namespace xtypes {

class TypeIdentifier;

class StringSTypeDefn final
{
public:
	StringSTypeDefn();

	~StringSTypeDefn();

	StringSTypeDefn(
		const StringSTypeDefn& x);

	StringSTypeDefn(
		StringSTypeDefn&& x);

	StringSTypeDefn& operator=(
		const StringSTypeDefn& x);
 
	StringSTypeDefn& operator=(
		StringSTypeDefn&& x);

	inline void set_bound(SBound _bound) {
		bound_ = _bound;
	}

	inline SBound get_bound() const {
		return bound_;
	}

	inline SBound& get_bound() {
		return bound_;
	}

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
	SBound bound_;
};

class StringLTypeDefn final
{
public:

    StringLTypeDefn();

    ~StringLTypeDefn();

    StringLTypeDefn(
        const StringLTypeDefn& x);

    StringLTypeDefn(
        StringLTypeDefn&& x);

    StringLTypeDefn& operator=(
        const StringLTypeDefn& x);

    StringLTypeDefn& operator=(
        StringLTypeDefn&& x);

    inline void set_bound(
        LBound _bound)
    {
        bound_ = _bound;
    }

    inline LBound get_bound() const
    {
        return bound_;
    }

    inline LBound& get_bound()
    {
        return bound_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    LBound bound_;
};

class PlainCollectionHeader final
{
public:

    PlainCollectionHeader();

    ~PlainCollectionHeader();

    PlainCollectionHeader(
        const PlainCollectionHeader& x);

    PlainCollectionHeader(
        PlainCollectionHeader&& x);

    PlainCollectionHeader& operator=(
        const PlainCollectionHeader& x);

    PlainCollectionHeader& operator=(
        PlainCollectionHeader&& x);

    inline void set_equiv_kind(
        EquivalenceKind _equiv_kind)
    {
        equiv_kind_ = _equiv_kind;
    }

    inline EquivalenceKind get_equiv_kind() const
    {
        return equiv_kind_;
    }

    inline EquivalenceKind& get_equiv_kind()
    {
        return equiv_kind_;
    }
    
    inline void set_element_flags(
        CollectionElementFlag _element_flags)
    {
        element_flags_ = _element_flags;
    }

    inline CollectionElementFlag get_element_flags() const
    {
        return element_flags_;
    }

    inline CollectionElementFlag& get_element_flags()
    {
        return element_flags_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
  
private:

    EquivalenceKind equiv_kind_;
    CollectionElementFlag element_flags_;
};

class PlainSequenceSElemDefn final
{
public:

    PlainSequenceSElemDefn();

    ~PlainSequenceSElemDefn();

    PlainSequenceSElemDefn(
        const PlainSequenceSElemDefn& x);

    PlainSequenceSElemDefn(
        PlainSequenceSElemDefn&& x);

    PlainSequenceSElemDefn& operator=(
        const PlainSequenceSElemDefn& x);

    PlainSequenceSElemDefn& operator=(
        PlainSequenceSElemDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }
    
    inline void bound(
        SBound _bound)
    {
        bound_ = _bound;
    }

    inline SBound get_bound() const
    {
        return bound_;
    }

    inline SBound& get_bound()
    {
        return bound_;
    }
    
    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    SBound bound_;
    TypeIdentifier* element_identifier_;
};

class PlainSequenceLElemDefn final
{
public:

    PlainSequenceLElemDefn();

    ~PlainSequenceLElemDefn();

    PlainSequenceLElemDefn(
        const PlainSequenceLElemDefn& x);

    PlainSequenceLElemDefn(
        PlainSequenceLElemDefn&& x);

    PlainSequenceLElemDefn& operator=(
        const PlainSequenceLElemDefn& x);

    PlainSequenceLElemDefn& operator=(
        PlainSequenceLElemDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }

    inline void bound(
        LBound _bound)
    {
        bound_ = _bound;
    }

    inline LBound get_bound() const
    {
        return bound_;
    }

    inline LBound& get_bound()
    {
        return bound_;
    }

    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    LBound bound_;
    TypeIdentifier* element_identifier_;
};

class PlainArraySElemDefn final
{
public:

    PlainArraySElemDefn();

    ~PlainArraySElemDefn();

    PlainArraySElemDefn(
        const PlainArraySElemDefn& x);

    PlainArraySElemDefn(
        PlainArraySElemDefn&& x);

    PlainArraySElemDefn& operator=(
        const PlainArraySElemDefn& x);

    PlainArraySElemDefn& operator=(
        PlainArraySElemDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }
    
    inline void set_array_bound_seq(
        const SBoundSeq& _array_bound_seq)
    {
        array_bound_seq_ = _array_bound_seq;
    }

    inline void set_array_bound_seq(
        SBoundSeq&& _array_bound_seq)
    {
        array_bound_seq_ = std::move(_array_bound_seq);
    }

    inline const SBoundSeq& get_array_bound_seq() const
    {
        return array_bound_seq_;
    }

    inline SBoundSeq& get_array_bound_seq()
    {
        return array_bound_seq_;
    }
    
    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    SBoundSeq array_bound_seq_;
    TypeIdentifier* element_identifier_;
};
 

class PlainArrayLElemDefn final
{
public:

    PlainArrayLElemDefn();

    ~PlainArrayLElemDefn();

    PlainArrayLElemDefn(
        const PlainArrayLElemDefn& x);

    PlainArrayLElemDefn(
        PlainArrayLElemDefn&& x);

    PlainArrayLElemDefn& operator=(
        const PlainArrayLElemDefn& x);

    PlainArrayLElemDefn& operator=(
        PlainArrayLElemDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }

    inline void set_array_bound_seq(
        const LBoundSeq& _array_bound_seq)
    {
        array_bound_seq_ = _array_bound_seq;
    }

    inline void set_array_bound_seq(
        LBoundSeq&& _array_bound_seq)
    {
        array_bound_seq_ = std::move(_array_bound_seq);
    }

    inline const LBoundSeq& get_array_bound_seq() const
    {
        return array_bound_seq_;
    }

    inline LBoundSeq& get_array_bound_seq()
    {
        return array_bound_seq_;
    }
    
    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    LBoundSeq array_bound_seq_;
    TypeIdentifier* element_identifier_;
};

class PlainMapSTypeDefn final
{
public:

    PlainMapSTypeDefn();

    ~PlainMapSTypeDefn();

    PlainMapSTypeDefn(
        const PlainMapSTypeDefn& x);

    PlainMapSTypeDefn(
        PlainMapSTypeDefn&& x);

    PlainMapSTypeDefn& operator=(
        const PlainMapSTypeDefn& x);

    PlainMapSTypeDefn& operator=(
        PlainMapSTypeDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }
    
    inline void set_bound(
        SBound _bound)
    {
        bound_ = _bound;
    }

    inline SBound get_bound() const
    {
        return bound_;
    }

    inline SBound& get_bound()
    {
        return bound_;
    }
   
    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }
    
    inline void set_key_flags(
        CollectionElementFlag _key_flags)
    {
        key_flags_ = _key_flags;
    }

    inline CollectionElementFlag get_key_flags() const
    {
        return key_flags_;
    }

    inline CollectionElementFlag& get_key_flags()
    {
        return key_flags_;
    }
   
    void set_key_identifier(
        const TypeIdentifier* _key_identifier);

    inline const TypeIdentifier* get_key_identifier() const
    {
        return key_identifier_;
    }

    inline TypeIdentifier* get_key_identifier()
    {
        return key_identifier_;
    }
public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    SBound bound_;
    TypeIdentifier* element_identifier_;
    CollectionElementFlag key_flags_;
    TypeIdentifier* key_identifier_;
};

class PlainMapLTypeDefn final
{
public:

    PlainMapLTypeDefn();

    ~PlainMapLTypeDefn();

    PlainMapLTypeDefn(
        const PlainMapLTypeDefn& x);

    PlainMapLTypeDefn(
        PlainMapLTypeDefn&& x);

    PlainMapLTypeDefn& operator=(
        const PlainMapLTypeDefn& x);

    PlainMapLTypeDefn& operator=(
        PlainMapLTypeDefn&& x);

    inline void set_header(
        const PlainCollectionHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(
        PlainCollectionHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const PlainCollectionHeader& get_header() const
    {
        return header_;
    }

    inline PlainCollectionHeader& get_header()
    {
        return header_;
    }

    inline void set_bound(
        LBound _bound)
    {
        bound_ = _bound;
    }

    inline LBound get_bound() const
    {
        return bound_;
    }

    inline LBound& get_bound()
    {
        return bound_;
    }

    void set_element_identifier(
        const TypeIdentifier* _element_identifier);

    inline const TypeIdentifier* get_element_identifier() const
    {
        return element_identifier_;
    }

    inline TypeIdentifier* get_element_identifier()
    {
        return element_identifier_;
    }

    inline void set_key_flags(
        CollectionElementFlag _key_flags)
    {
        key_flags_ = _key_flags;
    }

    inline CollectionElementFlag get_key_flags() const
    {
        return key_flags_;
    }

    inline CollectionElementFlag& get_key_flags()
    {
        return key_flags_;
    }

    void set_key_identifier(
        const TypeIdentifier* _key_identifier);

    inline const TypeIdentifier* get_key_identifier() const
    {
        return key_identifier_;
    }

    inline TypeIdentifier* get_key_identifier()
    {
        return key_identifier_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    PlainCollectionHeader header_;
    LBound bound_;
    TypeIdentifier* element_identifier_;
    CollectionElementFlag key_flags_;
    TypeIdentifier* key_identifier_;
};

class StronglyConnectedComponentId final
{
public:

    StronglyConnectedComponentId();

    ~StronglyConnectedComponentId(){}

    StronglyConnectedComponentId(
        const StronglyConnectedComponentId& x);

    StronglyConnectedComponentId(
        StronglyConnectedComponentId&& x);

    StronglyConnectedComponentId& operator=(
        const StronglyConnectedComponentId& x);

    StronglyConnectedComponentId& operator=(
        StronglyConnectedComponentId&& x);

    inline void set_sc_component_id(
        const TypeObjectHashId& _sc_component_id)
    {
        sc_component_id_ = _sc_component_id;
    }

    inline void set_sc_component_id(
        TypeObjectHashId&& _sc_component_id)
    {
        sc_component_id_ = std::move(_sc_component_id);
    }

    inline const TypeObjectHashId& get_sc_component_id() const
    {
        return sc_component_id_;
    }

    inline TypeObjectHashId& get_sc_component_id()
    {
        return sc_component_id_;
    }

    inline void set_scc_length(
        int32_t _scc_length)
    {
        scc_length_ = _scc_length;
    }

    inline int32_t get_scc_length() const
    {
        return scc_length_;
    }

    inline int32_t& get_scc_length()
    {
        return scc_length_;
    }

    inline void set_scc_index(
        int32_t _scc_index)
    {
        scc_index_ = _scc_index;
    }

    inline int32_t get_scc_index() const
    {
        return scc_index_;
    }

    inline int32_t& get_scc_index()
    {
        return scc_index_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeObjectHashId sc_component_id_;
    int32_t scc_length_;
    int32_t scc_index_;
};

class ExtendedTypeDefn final
{
public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
};

}
}

#endif

