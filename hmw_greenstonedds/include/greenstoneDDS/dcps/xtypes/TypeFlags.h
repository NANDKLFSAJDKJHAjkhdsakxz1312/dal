#ifndef __MEMBER_FLAG_H__
#define __MEMBER_FLAG_H__

#include "TypeDefs.h"

#include <bitset>

namespace dds {
namespace xtypes {

class MemberFlag
{
public:

    MemberFlag()
    {
    }

    MemberFlag(
        const MemberFlag& x)
        : MemberFlag_(x.MemberFlag_)
    {
    }

    MemberFlag(
        MemberFlag&& x)
        : MemberFlag_(std::move(x.MemberFlag_))
    {
    }

    MemberFlag& operator =(
        const MemberFlag& x)
    {
        MemberFlag_ = x.MemberFlag_;
        return *this;
    }

    MemberFlag& operator =(
        MemberFlag&& x)
    {
        MemberFlag_ = std::move(x.MemberFlag_);
        return *this;
    }

    // T1 | 00 = INVALID, 01 = DISCARD
    bool TRY_CONSTRUCT1() const
    {
        return MemberFlag_.test(0);
    }

    void TRY_CONSTRUCT1(
        bool b)
    {
        b ? MemberFlag_.set(0) : MemberFlag_.reset(0);
    }

    // T2 | 10 = USE_DEFAULT, 11 = TRIM
    bool TRY_CONSTRUCT2() const
    {
        return MemberFlag_.test(1);
    }

    void TRY_CONSTRUCT2(
        bool b)
    {
        b ? MemberFlag_.set(1) : MemberFlag_.reset(1);
    }

    // X  StructMember, UnionMember,
    //    CollectionElement
    bool IS_EXTERNAL() const
    {
        return MemberFlag_.test(2);
    }

    void IS_EXTERNAL(
        bool b)
    {
        b ? MemberFlag_.set(2) : MemberFlag_.reset(2);
    }

    // O  StructMember
    bool IS_OPTIONAL() const
    {
        return MemberFlag_.test(3);
    }

    void IS_OPTIONAL(
        bool b)
    {
        b ? MemberFlag_.set(3) : MemberFlag_.reset(3);
    }

    // M  StructMember
    bool IS_MUST_UNDERSTAND() const
    {
        return MemberFlag_.test(4);
    }

    void IS_MUST_UNDERSTAND(
        bool b)
    {
        b ? MemberFlag_.set(4) : MemberFlag_.reset(4);
    }

    // K  StructMember, UnionDiscriminator
    bool IS_KEY() const
    {
        return MemberFlag_.test(5);
    }

    void IS_KEY(
        bool b)
    {
        b ? MemberFlag_.set(5) : MemberFlag_.reset(5);
    }

    // D  UnionMember, EnumerationLiteral
    bool IS_DEFAULT() const
    {
        return MemberFlag_.test(6);
    }

    void IS_DEFAULT(
        bool b)
    {
        b ? MemberFlag_.set(6) : MemberFlag_.reset(6);
    }

    bool operator ==(
        const MemberFlag& other) const
    {
        return MemberFlag_ == other.MemberFlag_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
    std::bitset<16> MemberFlag_;
};

typedef MemberFlag CollectionElementFlag;   // T1, T2, X
typedef MemberFlag StructMemberFlag;        // T1, T2, O, M, K, X
typedef MemberFlag UnionMemberFlag;         // T1, T2, D, X
typedef MemberFlag UnionDiscriminatorFlag;  // T1, T2, K
typedef MemberFlag EnumeratedLiteralFlag;   // D
typedef MemberFlag AnnotationParameterFlag; // Unused. No flags apply
typedef MemberFlag AliasMemberFlag;         // Unused. No flags apply
typedef MemberFlag BitflagFlag;             // Unused. No flags apply
typedef MemberFlag BitsetMemberFlag;        // Unused. No flags apply


class TypeFlag
{
public:

    TypeFlag()
    {
    }

    TypeFlag(
        const TypeFlag& x)
        : TypeFlag_(x.TypeFlag_)
    {
    }

    TypeFlag(
        TypeFlag&& x)
        : TypeFlag_(std::move(x.TypeFlag_))
    {
    }

    TypeFlag& operator =(
        const TypeFlag& x)
    {
        TypeFlag_ = x.TypeFlag_;
        return *this;
    }

    TypeFlag& operator =(
        TypeFlag&& x)
    {
        TypeFlag_ = std::move(x.TypeFlag_);
        return *this;
    }

    // F |
    bool IS_FINAL() const
    {
        return TypeFlag_.test(0);
    }

    void IS_FINAL(
        bool b)
    {
        b ? TypeFlag_.set(0) : TypeFlag_.reset(0);
    }

    // A |-  Struct, Union
    bool IS_APPENDABLE() const
    {
        return TypeFlag_.test(1);
    }

    void IS_APPENDABLE(
        bool b)
    {
        b ? TypeFlag_.set(1) : TypeFlag_.reset(1);
    }

    // M |   (exactly one flag)
    bool IS_MUTABLE() const
    {
        return TypeFlag_.test(2);
    }

    void IS_MUTABLE(
        bool b)
    {
        b ? TypeFlag_.set(2) : TypeFlag_.reset(2);
    }

    // N     Struct, Union
    bool IS_NESTED() const
    {
        return TypeFlag_.test(3);
    }

    void IS_NESTED(
        bool b)
    {
        b ? TypeFlag_.set(3) : TypeFlag_.reset(3);
    }

    // H     Struct
    bool IS_AUTOID_HASH() const
    {
        return TypeFlag_.test(4);
    }

    void IS_AUTOID_HASH(
        bool b)
    {
        b ? TypeFlag_.set(4) : TypeFlag_.reset(4);
    }

    bool operator ==(
        const TypeFlag& other) const
    {
        return TypeFlag_ == other.TypeFlag_;
    }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    std::bitset<16> TypeFlag_;
};

typedef TypeFlag StructTypeFlag;        // All flags apply
typedef TypeFlag UnionTypeFlag;         // All flags apply
typedef TypeFlag CollectionTypeFlag;    // Unused. No flags apply
typedef TypeFlag AnnotationTypeFlag;    // Unused. No flags apply
typedef TypeFlag AliasTypeFlag;         // Unused. No flags apply
typedef TypeFlag EnumTypeFlag;          // Unused. No flags apply
typedef TypeFlag BitmaskTypeFlag;       // Unused. No flags apply
typedef TypeFlag BitsetTypeFlag;        // Unused. No flags apply

// Mask used to remove the flags that do no affect assignability
const uint16_t TypeFlagMinimalMask = 0x0007; // Selects  M, A, F


// ID of a type member
const uint32_t ANNOTATION_STR_VALUE_MAX_LEN = 128;
const uint32_t ANNOTATION_OCTETSEC_VALUE_MAX_LEN = 128;

}
}


#endif

