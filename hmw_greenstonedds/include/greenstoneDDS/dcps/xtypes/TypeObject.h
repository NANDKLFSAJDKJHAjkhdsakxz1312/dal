#ifndef __TYPE_OBJECT_H__
#define __TYPE_OBJECT_H__

#include "TypeDefs.h"
#include "TypeKind.h"
#include "TypeFlags.h"
#include "TypeIdentifier.h"
#include "AnnotationDefs.h"

#include <cstdint>
#include <array>
#include <vector>

namespace dds{
namespace xtypes{

class CommonStructMember
{
public:

    CommonStructMember(){}

    ~CommonStructMember(){}
    
    CommonStructMember(const CommonStructMember& x);

    CommonStructMember(CommonStructMember&& x);

    CommonStructMember& operator=(const CommonStructMember& x);

    CommonStructMember& operator=(CommonStructMember&& x);

    inline void set_member_id(
        const MemberId& _member_id) {
        member_id_ = _member_id;
    }

    inline void set_member_id(
        MemberId&& _member_id) {
        member_id_ = std::move(_member_id);
    }

    inline const MemberId& get_member_id() const { return member_id_; }

    inline MemberId& get_member_id() { return member_id_; }

    inline void set_member_flags(
        const StructMemberFlag& _member_flags) {
        member_flags_ = _member_flags;
    }

    inline void set_member_flags(
        StructMemberFlag&& _member_flags) {
        member_flags_ = std::move(_member_flags);
    }

    inline const StructMemberFlag& get_member_flags() const { return member_flags_; }

    inline StructMemberFlag& get_member_flags() { return member_flags_; }

    inline void set_member_type_id(
        const TypeIdentifier& _member_type_id) {
        member_type_id_ = _member_type_id;
    }

    inline void set_member_type_id(
        TypeIdentifier&& _member_type_id) {
        member_type_id_ = std::move(_member_type_id);
    }

    inline const TypeIdentifier& get_member_type_id() const { return member_type_id_; }

    inline TypeIdentifier& get_member_type_id() { return member_type_id_; }

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    MemberId member_id_;

    StructMemberFlag member_flags_;

    TypeIdentifier member_type_id_;
};

class CompleteMemberDetail
{
public:

    CompleteMemberDetail();

    ~CompleteMemberDetail();

    CompleteMemberDetail(const CompleteMemberDetail& x);

    CompleteMemberDetail(CompleteMemberDetail&& x);

    CompleteMemberDetail& operator=(const CompleteMemberDetail& x);

    CompleteMemberDetail& operator=(CompleteMemberDetail&& x);

    inline void set_name(const MemberName& _name)
    {
        name_ = _name;
    }

    inline void set_name(MemberName&& _name)
    {
        name_ = std::move(_name);
    }

    inline const MemberName& get_name() const { return name_; }

    inline MemberName& get_name() { return name_; }

    inline void set_ann_builtin(const AppliedBuiltinMemberAnnotations& _ann_builtin)
    {
        ann_builtin_ = _ann_builtin;
    }

    inline void set_ann_builtin(AppliedBuiltinMemberAnnotations&& _ann_builtin)
    {
        ann_builtin_ = std::move(_ann_builtin);
    }

    inline const AppliedBuiltinMemberAnnotations& get_ann_builtin() const { return ann_builtin_; }

    inline AppliedBuiltinMemberAnnotations& get_ann_builtin() { return ann_builtin_; }

    inline void set_ann_custom(const AppliedAnnotationSeq& _ann_custom)
    {
        ann_custom_ = _ann_custom;
    }

    inline void set_ann_custom(AppliedAnnotationSeq&& _ann_custom)
    {
        ann_custom_ = std::move(_ann_custom);
    }

    inline const AppliedAnnotationSeq& get_ann_custom() const { return ann_custom_; }

    inline AppliedAnnotationSeq& get_ann_custom() { return ann_custom_; }

    bool operator==(const CompleteMemberDetail& other) const;

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    MemberName name_;
    AppliedBuiltinMemberAnnotations ann_builtin_;
    AppliedAnnotationSeq ann_custom_;
};

class MinimalMemberDetail final
{
public:

    MinimalMemberDetail(){}

    ~MinimalMemberDetail(){}

    MinimalMemberDetail(const MinimalMemberDetail& x) = default;

    MinimalMemberDetail(MinimalMemberDetail&& x) = default;

    MinimalMemberDetail& operator=(const MinimalMemberDetail& x) = default;

    MinimalMemberDetail& operator=(MinimalMemberDetail&& x) = default;

    inline void set_name_hash(
        const NameHash& _name_hash) {
        name_hash_ = _name_hash;
    }

    inline void set_name_hash(
        NameHash&& _name_hash) {
        name_hash_ = std::move(_name_hash);
    }

    inline const NameHash& get_name_hash() const { return name_hash_; }

    inline NameHash& get_name_hash() { return name_hash_; }

    bool operator==(
        const MinimalMemberDetail& other) const;

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    NameHash name_hash_;
};

class CompleteStructMember
{
public:

    CompleteStructMember(){}

    ~CompleteStructMember(){}
    
    CompleteStructMember(const CompleteStructMember& x) = default;

    CompleteStructMember(CompleteStructMember&& x) = default;

    CompleteStructMember& operator=(const CompleteStructMember& x) = default;

    CompleteStructMember& operator=(CompleteStructMember&& x) = default;

    inline void set_common(
        const CommonStructMember& _common) {
        common_ = _common;
    }

    inline void set_common(
        CommonStructMember&& _common) {
        common_ = std::move(_common);
    }

    inline const CommonStructMember& get_common() const { return common_; }

    inline CommonStructMember& get_common() { return common_; }

    inline void set_detail(
        const CompleteMemberDetail& _detail) {
        detail_ = _detail;
    }
    inline void set_detail(
        CompleteMemberDetail&& _detail) {
        detail_ = std::move(_detail);
    }
    inline const CompleteMemberDetail& get_detail() const { return detail_; }

    inline CompleteMemberDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteStructMember& other) const;

public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
private:

    CommonStructMember common_;
    CompleteMemberDetail detail_;
};

typedef std::vector<CompleteStructMember> CompleteStructMemberSeq;

class MinimalStructMember
{
public:

    MinimalStructMember() {};

    ~MinimalStructMember() {}
    
    MinimalStructMember(const MinimalStructMember& x) = default;

    MinimalStructMember(MinimalStructMember&& x) = default;

    MinimalStructMember& operator=(const MinimalStructMember& x) = default;

    MinimalStructMember& operator=(MinimalStructMember&& x) = default;

    inline void set_common(
        const CommonStructMember& _common) {
        common_ = _common;
    }

    inline void set_common(
        CommonStructMember&& _common) {
        common_ = std::move(_common);
    }

    inline const CommonStructMember& get_common() const { return common_; }

    inline CommonStructMember& get_common() { return common_; }

    inline void set_detail(
        const MinimalMemberDetail& _detail) {
        detail_ = _detail;
    }

    inline void set_detail(
        MinimalMemberDetail&& _detail) {
        detail_ = std::move(_detail);
    }

    inline const MinimalMemberDetail& get_detail() const { return detail_; }

    inline MinimalMemberDetail& get_detail() { return detail_; }

    bool operator==(
        const MinimalStructMember& other) const;
public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonStructMember common_;
    MinimalMemberDetail detail_;
};

typedef std::vector<MinimalStructMember> MinimalStructMemberSeq;

class AppliedBuiltinTypeAnnotations
{
public:

    AppliedBuiltinTypeAnnotations();

    ~AppliedBuiltinTypeAnnotations();

    AppliedBuiltinTypeAnnotations(const AppliedBuiltinTypeAnnotations& x);

    AppliedBuiltinTypeAnnotations(AppliedBuiltinTypeAnnotations&& x);

    AppliedBuiltinTypeAnnotations& operator=(const AppliedBuiltinTypeAnnotations& x);

    AppliedBuiltinTypeAnnotations& operator=(AppliedBuiltinTypeAnnotations&& x);

    inline void set_verbatim(const AppliedVerbatimAnnotation& _verbatim)
    {
        verbatim_ = _verbatim;
    }
    inline void set_verbatim(AppliedVerbatimAnnotation&& _verbatim)
    {
        verbatim_ = std::move(_verbatim);
    }

    inline const AppliedVerbatimAnnotation& get_verbatim() const { return verbatim_; }

    inline AppliedVerbatimAnnotation& get_verbatim() { return verbatim_; }

    bool operator==(
        const AppliedBuiltinTypeAnnotations& other) const;
public:
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
private:

    AppliedVerbatimAnnotation verbatim_;
};

class MinimalTypeDetail
{
public:

    inline bool operator==(
        const MinimalTypeDetail&) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
};

class CompleteTypeDetail
{
public:

    CompleteTypeDetail();

    ~CompleteTypeDetail();
    
    CompleteTypeDetail(const CompleteTypeDetail& x);
    
    CompleteTypeDetail(CompleteTypeDetail&& x);
    
    CompleteTypeDetail& operator=(const CompleteTypeDetail& x);
   
    CompleteTypeDetail& operator=(CompleteTypeDetail&& x);

    inline void set_ann_builtin(const AppliedBuiltinTypeAnnotations& _ann_builtin)
    {
        ann_builtin_ = _ann_builtin;
    }
    inline void set_ann_builtin(AppliedBuiltinTypeAnnotations&& _ann_builtin)
    {
        ann_builtin_ = std::move(_ann_builtin);
    }
    inline const AppliedBuiltinTypeAnnotations& get_ann_builtin() const { return ann_builtin_; }

    inline AppliedBuiltinTypeAnnotations& get_ann_builtin() { return ann_builtin_; }

    inline void set_ann_custom(const AppliedAnnotationSeq& _ann_custom)
    {
        ann_custom_ = _ann_custom;
    }
    inline void set_ann_custom(AppliedAnnotationSeq&& _ann_custom)
    {
        ann_custom_ = std::move(_ann_custom);
    }

    inline const AppliedAnnotationSeq& get_ann_custom() const { return ann_custom_; }

    inline AppliedAnnotationSeq& get_ann_custom() { return ann_custom_; }

    inline void set_type_name(const QualifiedTypeName& _type_name)
    {
        type_name_ = _type_name;
    }

    inline void set_type_name(QualifiedTypeName&& _type_name) 
    {
        type_name_ = std::move(_type_name);
    }

    inline const QualifiedTypeName& get_type_name() const { return type_name_; }

    inline QualifiedTypeName& get_type_name() { return type_name_; }

    bool operator==(const CompleteTypeDetail& other) const;

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

private:
    AppliedBuiltinTypeAnnotations ann_builtin_;
    AppliedAnnotationSeq ann_custom_;
    QualifiedTypeName type_name_;
};

class CompleteStructHeader
{
public:

    CompleteStructHeader(){}

    ~CompleteStructHeader(){}

    CompleteStructHeader(const CompleteStructHeader& x) = default;

    CompleteStructHeader(CompleteStructHeader&& x) = default;

    CompleteStructHeader& operator=(const CompleteStructHeader& x) = default;

    CompleteStructHeader& operator=(CompleteStructHeader&& x) = default;

    inline void set_base_type(
        const TypeIdentifier& _base_type) {
        base_type_ = _base_type;
    }
    inline void set_base_type(
        TypeIdentifier&& _base_type) {
        base_type_ = std::move(_base_type);
    }
    inline const TypeIdentifier& get_base_type() const { return base_type_; }

    inline TypeIdentifier& get_base_type() { return base_type_; }

    inline void set_detail(
        const CompleteTypeDetail& _detail) {
        detail_ = _detail;
    }
    inline void set_detail(
        CompleteTypeDetail&& _detail) {
        detail_ = std::move(_detail);
    }
    inline const CompleteTypeDetail& get_detail() const { return detail_; }

    inline CompleteTypeDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteStructHeader& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeIdentifier base_type_;
    CompleteTypeDetail detail_;
};

class MinimalStructHeader
{
public:

    MinimalStructHeader(){}

    ~MinimalStructHeader(){}

    MinimalStructHeader(const MinimalStructHeader& x) = default;

    MinimalStructHeader(MinimalStructHeader&& x) = default;

    MinimalStructHeader& operator=(const MinimalStructHeader& x) = default;

    MinimalStructHeader& operator=(MinimalStructHeader&& x) = default;

    inline void set_base_type(
        const TypeIdentifier& _base_type) {
        base_type_ = _base_type;
    }
    inline void set_base_type(
        TypeIdentifier&& _base_type) {
        base_type_ = std::move(_base_type);
    }
    inline const TypeIdentifier& get_base_type() const { return base_type_; }

    inline TypeIdentifier& get_base_type() { return base_type_; }

    inline void set_detail(
        const MinimalTypeDetail& _detail) {
        detail_ = _detail;
    }
    inline void set_detail(
        MinimalTypeDetail&& _detail) {
        detail_ = std::move(_detail);
    }
    inline const MinimalTypeDetail& get_detail() const { return detail_; }

    inline MinimalTypeDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteStructHeader& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeIdentifier base_type_;
    MinimalTypeDetail detail_;
};

class CompleteStructType
{
public:

    CompleteStructType(){}

    ~CompleteStructType(){}

    CompleteStructType(const CompleteStructType& x) = default;

    CompleteStructType(CompleteStructType&& x) = default;

    CompleteStructType& operator=(const CompleteStructType& x) = default;

    CompleteStructType& operator=(CompleteStructType&& x) = default;

    inline void set_struct_flags(
        const StructTypeFlag& _struct_flags) {
        struct_flags_ = _struct_flags;
    }
    inline void set_struct_flags(
        StructTypeFlag&& _struct_flags) {
        struct_flags_ = std::move(_struct_flags);
    }
    inline const StructTypeFlag& get_struct_flags() const { return struct_flags_; }
    inline StructTypeFlag& get_struct_flags() { return struct_flags_; }

    inline void set_header(
        const CompleteStructHeader& _header) {
        header_ = _header;
    }
    inline void set_header(
        CompleteStructHeader&& _header) {
        header_ = std::move(_header);
    }
    inline const CompleteStructHeader& get_header() const { return header_; }
    inline CompleteStructHeader& get_header() { return header_; }

    inline void set_member_seq(
        const CompleteStructMemberSeq& _member_seq) {
        member_seq_ = _member_seq;
    }
    inline void set_member_seq(
        CompleteStructMemberSeq&& _member_seq) {
        member_seq_ = std::move(_member_seq);
    }
    inline const CompleteStructMemberSeq& get_member_seq() const { return member_seq_; }
    inline CompleteStructMemberSeq& get_member_seq() { return member_seq_; }

    bool operator==(
        const CompleteStructType& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    StructTypeFlag struct_flags_;
    CompleteStructHeader header_;
    CompleteStructMemberSeq member_seq_;
};

class MinimalStructType
{
public:

    MinimalStructType(){}

    ~MinimalStructType(){}

    MinimalStructType(const MinimalStructType& x) = default;

    MinimalStructType(MinimalStructType&& x) = default;
    
    MinimalStructType& operator=(const MinimalStructType& x) = default;

    MinimalStructType& operator=(MinimalStructType&& x) = default;

    inline void set_struct_flags(
        const StructTypeFlag& _struct_flags) {
        struct_flags_ = _struct_flags;
    }
    inline void set_struct_flags(
        StructTypeFlag&& _struct_flags) {
        struct_flags_ = std::move(_struct_flags);
    }
    inline const StructTypeFlag& get_struct_flags() const { return struct_flags_; }
    inline StructTypeFlag& get_struct_flags() { return struct_flags_; }

    inline void set_header(
        const MinimalStructHeader& _header) {
        header_ = _header;
    }
    inline void set_header(
        MinimalStructHeader&& _header) {
        header_ = std::move(_header);
    }
    inline const MinimalStructHeader& get_header() const { return header_; }
    inline MinimalStructHeader& get_header() { return header_; }

    inline void set_member_seq(
        const MinimalStructMemberSeq& _member_seq) {
        member_seq_ = _member_seq;
    }
    inline void set_member_seq(
        MinimalStructMemberSeq&& _member_seq) {
        member_seq_ = std::move(_member_seq);
    }
    inline const MinimalStructMemberSeq& get_member_seq() const { return member_seq_; }

    inline MinimalStructMemberSeq& get_member_seq() { return member_seq_; }

    bool operator==(
        const CompleteStructType& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    StructTypeFlag struct_flags_;
    MinimalStructHeader header_;
    MinimalStructMemberSeq member_seq_;
};

typedef std::vector<int32_t> UnionCaseLabelSeq;

class CommonUnionMember
{
public:

    CommonUnionMember() = default;

    ~CommonUnionMember() = default;

    CommonUnionMember(const CommonUnionMember& x) = default;
    
    CommonUnionMember(CommonUnionMember&& x) = default;

    CommonUnionMember& operator=(const CommonUnionMember& x) = default;

    CommonUnionMember& operator=(CommonUnionMember&& x) = default;

    inline void set_member_id(
        const MemberId& _member_id) {
        member_id_ = _member_id;
    }
    inline void set_member_id(
        MemberId&& _member_id) {
        member_id_ = std::move(_member_id);
    }
    inline const MemberId& get_member_id() const { return member_id_; }
    inline MemberId& get_member_id() { return member_id_; }

    inline void set_member_flags(
        const UnionMemberFlag& _member_flags) {
        member_flags_ = _member_flags;
    }
    inline void set_member_flags(
        UnionMemberFlag&& _member_flags) {
        member_flags_ = std::move(_member_flags);
    }
    inline const UnionMemberFlag& get_member_flags() const { return member_flags_; }

    inline UnionMemberFlag& get_member_flags() { return member_flags_; }

    inline void set_type_id(
        const TypeIdentifier& _type_id) {
        type_id_ = _type_id;
    }
    inline void set_type_id(
        TypeIdentifier&& _type_id) {
        type_id_ = std::move(_type_id);
    }
    inline const TypeIdentifier& get_type_id() const { return type_id_; }

    inline TypeIdentifier& get_type_id() { return type_id_; }

    inline void set_label_seq(
        const UnionCaseLabelSeq& _label_seq) {
        label_seq_ = _label_seq;
    }
    inline void set_label_seq(
        UnionCaseLabelSeq&& _label_seq) {
        label_seq_ = std::move(_label_seq);
    }

    inline const UnionCaseLabelSeq& get_label_seq() const { return label_seq_; }

    inline UnionCaseLabelSeq& get_label_seq() { return label_seq_; }

    bool operator==(
        const CommonUnionMember& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    MemberId member_id_;
    UnionMemberFlag member_flags_;
    TypeIdentifier type_id_;
    UnionCaseLabelSeq label_seq_;
};


class CompleteUnionMember
{
public:

    CompleteUnionMember() = default;

    ~CompleteUnionMember() = default;
    
    CompleteUnionMember(const CompleteUnionMember& x) = default;

    CompleteUnionMember(CompleteUnionMember&& x) = default;

    CompleteUnionMember& operator=(const CompleteUnionMember& x) = default;

    CompleteUnionMember& operator=(CompleteUnionMember&& x) = default;

    inline void set_common(
        const CommonUnionMember& _common) {
        common_ = _common;
    }

    inline void set_common(
        CommonUnionMember&& _common) {
        common_ = std::move(_common);
    }

    inline const CommonUnionMember& get_common() const { return common_; }

    inline CommonUnionMember& get_common() { return common_; }

    inline void set_detail(
        const CompleteMemberDetail& _detail) {
        detail_ = _detail;
    }

    inline void set_detail(
        CompleteMemberDetail&& _detail) {
        detail_ = std::move(_detail);
    }

    inline const CompleteMemberDetail& get_detail() const { return detail_; }

    inline CompleteMemberDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteUnionMember& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonUnionMember common_;
    CompleteMemberDetail detail_;
};

typedef std::vector<CompleteUnionMember> CompleteUnionMemberSeq;

class MinimalUnionMember
{
public:

    MinimalUnionMember() = default;

    ~MinimalUnionMember() = default;

    MinimalUnionMember(const MinimalUnionMember& x) = default;

    MinimalUnionMember(MinimalUnionMember&& x) = default;

    MinimalUnionMember& operator=(const MinimalUnionMember& x) = default;

    MinimalUnionMember& operator=(MinimalUnionMember&& x) = default;

    inline void set_common(
        const CommonUnionMember& _common) {
        common_ = _common;
    }

    inline void set_common(
        CommonUnionMember&& _common) {
        common_ = std::move(_common);
    }

    inline const CommonUnionMember& get_common() const { return common_; }

    inline CommonUnionMember& get_common() { return common_; }

    inline void set_detail(
        const MinimalMemberDetail& _detail) {
        detail_ = _detail;
    }

    inline void set_detail(
        MinimalMemberDetail&& _detail) {
        detail_ = std::move(_detail);
    }

    inline const MinimalMemberDetail& get_detail() const { return detail_; }

    inline MinimalMemberDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteUnionMember& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonUnionMember common_;
    MinimalMemberDetail detail_;
};

typedef std::vector<MinimalUnionMember> MinimalUnionMemberSeq;


class CommonDiscriminatorMember
{
public:

    CommonDiscriminatorMember() = default;

    ~CommonDiscriminatorMember() = default;

    CommonDiscriminatorMember(const CommonDiscriminatorMember& x) = default;

    CommonDiscriminatorMember(CommonDiscriminatorMember&& x) = default;

    CommonDiscriminatorMember& operator=(const CommonDiscriminatorMember& x) = default;

    CommonDiscriminatorMember& operator=(CommonDiscriminatorMember&& x) = default;

    inline void set_member_flags(
        const UnionDiscriminatorFlag& _member_flags) {
        member_flags_ = _member_flags;
    }
    inline void set_member_flags(
        UnionDiscriminatorFlag&& _member_flags) {
        member_flags_ = std::move(_member_flags);
    }
    inline const UnionDiscriminatorFlag& get_member_flags() const { return member_flags_; }
    inline UnionDiscriminatorFlag& get_member_flags() { return member_flags_; }

    inline void set_type_id(
        const TypeIdentifier& _type_id) {
        type_id_ = _type_id;
    }
    inline void set_type_id(
        TypeIdentifier&& _type_id) {
        type_id_ = std::move(_type_id);
    }
    inline const TypeIdentifier& get_type_id() const { return type_id_; }
    inline TypeIdentifier& get_type_id() { return type_id_; }

    bool operator==(
        const CommonDiscriminatorMember& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    UnionDiscriminatorFlag member_flags_;
    TypeIdentifier type_id_;
};

class CompleteDiscriminatorMember
{
public:

    CompleteDiscriminatorMember();

    ~CompleteDiscriminatorMember();

    CompleteDiscriminatorMember(const CompleteDiscriminatorMember& x);

    CompleteDiscriminatorMember(CompleteDiscriminatorMember&& x);

    CompleteDiscriminatorMember& operator=(const CompleteDiscriminatorMember& x);

    CompleteDiscriminatorMember& operator=(CompleteDiscriminatorMember&& x);

    inline void set_common(
        const CommonDiscriminatorMember& _common) {
        common_ = _common;
    }
    inline void set_common(
        CommonDiscriminatorMember&& _common) {
        common_ = std::move(_common);
    }
    inline const CommonDiscriminatorMember& get_common() const { return common_; }
    inline CommonDiscriminatorMember& get_common() { return common_; }

    inline void set_ann_builtin(
        const AppliedBuiltinTypeAnnotations& _ann_builtin) {
        ann_builtin_ = _ann_builtin;
    }
    inline void set_ann_builtin(
        AppliedBuiltinTypeAnnotations&& _ann_builtin) {
        ann_builtin_ = std::move(_ann_builtin);
    }
    inline const AppliedBuiltinTypeAnnotations& get_ann_builtin() const { return ann_builtin_; }
    inline AppliedBuiltinTypeAnnotations& get_ann_builtin() { return ann_builtin_; }

    inline void set_ann_custom(
        const AppliedAnnotationSeq& _ann_custom) {
        ann_custom_ = _ann_custom;
    }
    inline void set_ann_custom(
        AppliedAnnotationSeq&& _ann_custom) {
        ann_custom_ = std::move(_ann_custom);
    }
    inline const AppliedAnnotationSeq& get_ann_custom() const { return ann_custom_; }
    inline AppliedAnnotationSeq& get_ann_custom() { return ann_custom_; }

    bool operator==(const CompleteDiscriminatorMember& other) const ;

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonDiscriminatorMember common_;
    AppliedBuiltinTypeAnnotations ann_builtin_;
    AppliedAnnotationSeq ann_custom_;
};

class MinimalDiscriminatorMember
{
public:

    MinimalDiscriminatorMember() = default;

    ~MinimalDiscriminatorMember() = default;

    MinimalDiscriminatorMember(const MinimalDiscriminatorMember& x) = default;
    
    MinimalDiscriminatorMember(MinimalDiscriminatorMember&& x) = default;
    
    MinimalDiscriminatorMember& operator=(const MinimalDiscriminatorMember& x) = default;
    
    MinimalDiscriminatorMember& operator=(MinimalDiscriminatorMember&& x) = default;

    inline void set_common(
        const CommonDiscriminatorMember& _common) {
        common_ = _common;
    }
    inline void set_common(
        CommonDiscriminatorMember&& _common) {
        common_ = std::move(_common);
    }
    inline const CommonDiscriminatorMember& get_common() const { return common_; }
    inline CommonDiscriminatorMember& get_common() { return common_; }

    bool operator==(
        const MinimalDiscriminatorMember& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonDiscriminatorMember common_;
};

class CompleteUnionHeader
{
public:

    CompleteUnionHeader() = default;

    ~CompleteUnionHeader() = default;

    CompleteUnionHeader(const CompleteUnionHeader& x) = default;

    CompleteUnionHeader(CompleteUnionHeader&& x) = default;

    CompleteUnionHeader& operator=(const CompleteUnionHeader& x) = default;

    CompleteUnionHeader& operator=(CompleteUnionHeader&& x) = default;

    inline void set_detail(
        const CompleteTypeDetail& _detail) {
        detail_ = _detail;
    }

    inline void set_detail(
        CompleteTypeDetail&& _detail) {
        detail_ = std::move(_detail);
    }

    inline const CompleteTypeDetail& get_detail() const { return detail_; }

    inline CompleteTypeDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteUnionHeader& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CompleteTypeDetail detail_;
};

class MinimalUnionHeader
{
public:

    MinimalUnionHeader() = default;

    ~MinimalUnionHeader() = default;

    MinimalUnionHeader(const MinimalUnionHeader& x) = default;

    MinimalUnionHeader(MinimalUnionHeader&& x) = default;

    MinimalUnionHeader& operator=(const MinimalUnionHeader& x) = default;

    MinimalUnionHeader& operator=(MinimalUnionHeader&& x) = default;

    inline void set_detail(
        const MinimalTypeDetail& _detail) {
        detail_ = _detail;
    }

    inline void set_detail(
        MinimalTypeDetail&& _detail) {
        detail_ = std::move(_detail);
    }

    inline const MinimalTypeDetail& get_detail() const { return detail_; }

    inline MinimalTypeDetail& get_detail() { return detail_; }

    bool operator==(
        const CompleteUnionHeader& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    MinimalTypeDetail detail_;
};

class CompleteUnionType
{
public:

    CompleteUnionType() = default;

    ~CompleteUnionType() = default;

    CompleteUnionType(const CompleteUnionType& x) = default;

    CompleteUnionType(CompleteUnionType&& x) = default;

    CompleteUnionType& operator=(const CompleteUnionType& x) = default;

    CompleteUnionType& operator=(CompleteUnionType&& x) = default;

    inline void set_union_flags(
        const UnionTypeFlag& _union_flags) {
        union_flags_ = _union_flags;
    }

    inline void set_union_flags(
        UnionTypeFlag&& _union_flags) {
        union_flags_ = std::move(_union_flags);
    }

    inline const UnionTypeFlag& get_union_flags() const { return union_flags_; }

    inline UnionTypeFlag& get_union_flags() { return union_flags_; }

    inline void set_header(
        const CompleteUnionHeader& _header) {
        header_ = _header;
    }
    inline void set_header(
        CompleteUnionHeader&& _header) {
        header_ = std::move(_header);
    }
    inline const CompleteUnionHeader& get_header() const { return header_; }

    inline CompleteUnionHeader& get_header() { return header_; }

    inline void set_discriminator(
        const CompleteDiscriminatorMember& _discriminator) {
        discriminator_ = _discriminator;
    }

    inline void set_discriminator(
        CompleteDiscriminatorMember&& _discriminator) {
        discriminator_ = std::move(_discriminator);
    }

    inline const CompleteDiscriminatorMember& get_discriminator() const { return discriminator_; }

    inline CompleteDiscriminatorMember& get_discriminator() { return discriminator_; }

    inline void set_member_seq(
        const CompleteUnionMemberSeq& _member_seq) {
        member_seq_ = _member_seq;
    }
    inline void set_member_seq(
        CompleteUnionMemberSeq&& _member_seq) {
        member_seq_ = std::move(_member_seq);
    }
    inline const CompleteUnionMemberSeq& get_member_seq() const { return member_seq_; }

    inline CompleteUnionMemberSeq& get_member_seq() { return member_seq_; }

    bool operator==(
        const CompleteUnionType& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    UnionTypeFlag union_flags_;
    CompleteUnionHeader header_;
    CompleteDiscriminatorMember discriminator_;
    CompleteUnionMemberSeq member_seq_;
};

class MinimalUnionType
{
public:
    MinimalUnionType() = default;

    ~MinimalUnionType() = default;
    
    MinimalUnionType(const MinimalUnionType& x) = default;

    MinimalUnionType(MinimalUnionType&& x) = default;

    MinimalUnionType& operator=(const MinimalUnionType& x) = default;

    MinimalUnionType& operator=(MinimalUnionType&& x) = default;

    inline void set_union_flags(
        const UnionTypeFlag& _union_flags) {
        union_flags_ = _union_flags;
    }

    inline void set_union_flags(
        UnionTypeFlag&& _union_flags) {
        union_flags_ = std::move(_union_flags);
    }

    inline const UnionTypeFlag& get_union_flags() const { return union_flags_; }

    inline UnionTypeFlag& get_union_flags() { return union_flags_; }

    inline void set_header(
        const MinimalUnionHeader& _header) {
        header_ = _header;
    }

    inline void set_header(
        MinimalUnionHeader&& _header) {
        header_ = std::move(_header);
    }

    inline const MinimalUnionHeader& get_header() const { return header_; }

    inline MinimalUnionHeader& get_header() { return header_; }

    inline void set_discriminator(
        const MinimalDiscriminatorMember& _discriminator) {
        discriminator_ = _discriminator;
    }

    inline void set_discriminator(
        MinimalDiscriminatorMember&& _discriminator) {
        discriminator_ = std::move(_discriminator);
    }

    inline const MinimalDiscriminatorMember& get_discriminator() const { return discriminator_; }

    inline MinimalDiscriminatorMember& get_discriminator() { return discriminator_; }

    inline void set_member_seq(
        const MinimalUnionMemberSeq& _member_seq) {
        member_seq_ = _member_seq;
    }

    inline void set_member_seq(
        MinimalUnionMemberSeq&& _member_seq) {
        member_seq_ = std::move(_member_seq);
    }

    inline const MinimalUnionMemberSeq& get_member_seq() const { return member_seq_; }

    inline MinimalUnionMemberSeq& get_member_seq() { return member_seq_; }

    bool operator==(
        const CompleteUnionType& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    UnionTypeFlag union_flags_;
    MinimalUnionHeader header_;
    MinimalDiscriminatorMember discriminator_;
    MinimalUnionMemberSeq member_seq_;
};

class CommonAnnotationParameter
{
public:

    CommonAnnotationParameter();

    ~CommonAnnotationParameter();

    CommonAnnotationParameter(const CommonAnnotationParameter& x);

    CommonAnnotationParameter(CommonAnnotationParameter&& x);

    CommonAnnotationParameter& operator=(const CommonAnnotationParameter& x);

    CommonAnnotationParameter& operator=(CommonAnnotationParameter&& x);

    inline void set_member_flags(const AnnotationParameterFlag& _member_flags)
    {
        member_flags_ = _member_flags;
    }

    inline void set_member_flags(AnnotationParameterFlag&& _member_flags)
    {
        member_flags_ = std::move(_member_flags);
    }

    inline const AnnotationParameterFlag& get_member_flags() const { return member_flags_; }
    
    inline AnnotationParameterFlag& get_member_flags() { return member_flags_; }

    inline void set_member_type_id(const TypeIdentifier& _member_type_id)
    {
        member_type_id_ = _member_type_id;
    }
    
    inline void set_member_type_id(TypeIdentifier&& _member_type_id)
    {
        member_type_id_ = std::move(_member_type_id);
    }
    
    inline const TypeIdentifier& get_member_type_id() const { return member_type_id_; }
    
    inline TypeIdentifier& get_member_type_id() { return member_type_id_; }

    bool operator==(const CommonAnnotationParameter& other) const;
 
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
    AnnotationParameterFlag member_flags_;
    TypeIdentifier member_type_id_;
};


class CompleteAnnotationParameter
{
public:

    CompleteAnnotationParameter();
    ~CompleteAnnotationParameter();
    CompleteAnnotationParameter(const CompleteAnnotationParameter& x);
    CompleteAnnotationParameter(CompleteAnnotationParameter&& x);
    CompleteAnnotationParameter& operator=(const CompleteAnnotationParameter& x);
    CompleteAnnotationParameter& operator=(CompleteAnnotationParameter&& x);

    inline void set_common(
        const CommonAnnotationParameter& _common) {
        common_ = _common;
    }
    inline void set_common(
        CommonAnnotationParameter&& _common) {
        common_ = std::move(_common);
    }
    inline const CommonAnnotationParameter& get_common() const { return common_; }
    inline CommonAnnotationParameter& get_common() { return common_; }

    inline void set_name(
        const MemberName& _name) {
        name_ = _name;
    }
    inline void set_name(
        MemberName&& _name) {
        name_ = std::move(_name);
    }
    inline const MemberName& get_name() const { return name_; }
    inline MemberName& get_name() { return name_; }

    inline void set_default_value(
        const AnnotationParameterValue& _default_value) {
        default_value_ = _default_value;
    }
    inline void set_default_value(
        AnnotationParameterValue&& _default_value) {
        default_value_ = std::move(_default_value);
    }
    inline const AnnotationParameterValue& get_default_value() const { return default_value_; }
    inline AnnotationParameterValue& get_default_value() { return default_value_; }

    bool operator==(const CompleteAnnotationParameter& other) const;

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonAnnotationParameter common_;
    MemberName name_;
    AnnotationParameterValue default_value_;
};

typedef std::vector<CompleteAnnotationParameter> CompleteAnnotationParameterSeq;

class MinimalAnnotationParameter
{
public:

    MinimalAnnotationParameter();
    ~MinimalAnnotationParameter();
    MinimalAnnotationParameter(const MinimalAnnotationParameter& x);
    MinimalAnnotationParameter(MinimalAnnotationParameter&& x);
    MinimalAnnotationParameter& operator=(const MinimalAnnotationParameter& x);
    MinimalAnnotationParameter& operator=(MinimalAnnotationParameter&& x);

    inline void set_common(
        const CommonAnnotationParameter& _common) {
        common_ = _common;
    }
    inline void set_common(
        CommonAnnotationParameter&& _common) {
        common_ = std::move(_common);
    }
    inline const CommonAnnotationParameter& get_common() const { return common_; }
    inline CommonAnnotationParameter& get_common() { return common_; }

    inline void set_name(
        const MemberName& _name) {
        name_ = _name;
    }
    inline void set_name(
        MemberName&& _name) {
        name_ = std::move(_name);
    }
    inline const MemberName& get_name() const { return name_; }
    inline MemberName& get_name() { return name_; }

    inline void set_default_value(
        const AnnotationParameterValue& _default_value) {
        default_value_ = _default_value;
    }
    inline void set_default_value(
        AnnotationParameterValue&& _default_value) {
        default_value_ = std::move(_default_value);
    }
    inline const AnnotationParameterValue& get_default_value() const { return default_value_; }
    inline AnnotationParameterValue& get_default_value() { return default_value_; }

    bool operator==(const MinimalAnnotationParameter& other) const ;

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    CommonAnnotationParameter common_;
    MemberName name_;
    AnnotationParameterValue default_value_;
};

typedef std::vector<MinimalAnnotationParameter> MinimalAnnotationParameterSeq;

class CompleteAnnotationHeader
{
public:

    CompleteAnnotationHeader();
    ~CompleteAnnotationHeader();
    CompleteAnnotationHeader(const CompleteAnnotationHeader& x);
    CompleteAnnotationHeader(CompleteAnnotationHeader&& x);
    CompleteAnnotationHeader& operator=(const CompleteAnnotationHeader& x);
    CompleteAnnotationHeader& operator=(CompleteAnnotationHeader&& x);

    inline void set_annotation_name(
        const QualifiedTypeName& _annotation_name) {
        annotation_name_ = _annotation_name;
    }
    inline void set_annotation_name(
        QualifiedTypeName&& _annotation_name) {
        annotation_name_ = std::move(_annotation_name);
    }
    inline const QualifiedTypeName& get_annotation_name() const { return annotation_name_; }
    inline QualifiedTypeName& get_annotation_name() { return annotation_name_; }

    bool operator==(const CompleteAnnotationHeader& other) const ;

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    QualifiedTypeName annotation_name_;
};

/*struct MinimalAnnotationHeader {
    // Empty. Available for future extension
   };*/
class MinimalAnnotationHeader
{
public:

    MinimalAnnotationHeader();
    ~MinimalAnnotationHeader();
    MinimalAnnotationHeader(const MinimalAnnotationHeader& x);
    MinimalAnnotationHeader(MinimalAnnotationHeader&& x);
    MinimalAnnotationHeader& operator=(const MinimalAnnotationHeader& x);
    MinimalAnnotationHeader& operator=(MinimalAnnotationHeader&& x);

    inline DdsCdr& serialize(DdsCdr& cdr) const{ return cdr; }
    inline DdsCdr& deserialize(DdsCdr& cdr){ return cdr; }

    bool operator==(const MinimalAnnotationHeader& other) const;
    bool consistent() { return true; }
private:

};

class CompleteAnnotationType final
{
public:
    CompleteAnnotationType() ;
    ~CompleteAnnotationType();
    CompleteAnnotationType(const CompleteAnnotationType& x);
    CompleteAnnotationType(CompleteAnnotationType&& x);
    CompleteAnnotationType& operator=(const CompleteAnnotationType& x);
    CompleteAnnotationType& operator=(CompleteAnnotationType&& x);

    inline void set_annotation_flag(const AnnotationTypeFlag& _annotation_flag)
    {
        annotation_flag_ = _annotation_flag;
    }

    inline void set_annotation_flag(AnnotationTypeFlag&& _annotation_flag)
    {
        annotation_flag_ = std::move(_annotation_flag);
    }

    inline const AnnotationTypeFlag& get_annotation_flag() const { return annotation_flag_; }
    
    inline AnnotationTypeFlag& get_annotation_flag() { return annotation_flag_; }

    inline void set_header(const CompleteAnnotationHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(CompleteAnnotationHeader&& _header)
    {
        header_ = std::move(_header);
    }

    inline const CompleteAnnotationHeader& get_header() const { return header_; }
    
    inline CompleteAnnotationHeader& get_header() { return header_; }

    inline void set_member_seq(const CompleteAnnotationParameterSeq& _member_seq)
    {
        member_seq_ = _member_seq;
    }

    inline void set_member_seq(CompleteAnnotationParameterSeq&& _member_seq)
    {
        member_seq_ = std::move(_member_seq);
    }
    inline const CompleteAnnotationParameterSeq& get_member_seq() const { return member_seq_; }
    inline CompleteAnnotationParameterSeq& get_member_seq() { return member_seq_; }

    bool operator==(const CompleteAnnotationType& other) const;

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

private:
    AnnotationTypeFlag annotation_flag_;
    CompleteAnnotationHeader header_;
    CompleteAnnotationParameterSeq member_seq_;
};

class MinimalAnnotationType final
{
public:

    MinimalAnnotationType();
    ~MinimalAnnotationType();
    MinimalAnnotationType(const MinimalAnnotationType& x);
    MinimalAnnotationType(MinimalAnnotationType&& x);
    MinimalAnnotationType& operator=(const MinimalAnnotationType& x);
    MinimalAnnotationType& operator=(MinimalAnnotationType&& x);

    inline void set_annotation_flag(const AnnotationTypeFlag& _annotation_flag)
    {
        annotation_flag_ = _annotation_flag;
    }

    inline void set_annotation_flag(AnnotationTypeFlag&& _annotation_flag)
    {
        annotation_flag_ = std::move(_annotation_flag);
    }

    inline const AnnotationTypeFlag& get_annotation_flag() const { return annotation_flag_; }
    
    inline AnnotationTypeFlag& get_annotation_flag() { return annotation_flag_; }

    inline void set_header(const MinimalAnnotationHeader& _header)
    {
        header_ = _header;
    }

    inline void set_header(MinimalAnnotationHeader&& _header)
    {
        header_ = std::move(_header);
    }
    inline const MinimalAnnotationHeader& get_header() const { return header_; }
    
    inline MinimalAnnotationHeader& get_header() { return header_; }

    inline void set_member_seq(const MinimalAnnotationParameterSeq& _member_seq)
    {
        member_seq_ = _member_seq;
    }

    inline void set_member_seq(MinimalAnnotationParameterSeq&& _member_seq)
    {
        member_seq_ = std::move(_member_seq);
    }

    inline const MinimalAnnotationParameterSeq& get_member_seq() const { return member_seq_; }
    
    inline MinimalAnnotationParameterSeq& get_member_seq() { return member_seq_; }

    bool operator==(const MinimalAnnotationType& other) const;

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
    AnnotationTypeFlag annotation_flag_;
    MinimalAnnotationHeader header_;
    MinimalAnnotationParameterSeq member_seq_;
};

class CommonAliasBody
{
private:

    AliasMemberFlag related_flags_;
    TypeIdentifier related_type_;
};

class CompleteAliasBody
{
private:

    CommonAliasBody common_;
    AppliedBuiltinMemberAnnotations ann_builtin_;
    AppliedAnnotationSeq ann_custom_;
};


class MinimalAliasBody
{
private:

    CommonAliasBody common_;
};

class CompleteAliasHeader
{

private:

    CompleteTypeDetail detail_;
};


class MinimalAliasHeader
{

};


class CompleteAliasType
{
public:

private:

    AliasTypeFlag alias_flags_;
    CompleteAliasHeader header_;
    CompleteAliasBody body_;
};

class MinimalAliasType
{

private:

    AliasTypeFlag alias_flags_;
    MinimalAliasHeader header_;
    MinimalAliasBody body_;
};

// ----- Collection -----

class CompleteElementDetail
{
public:
    CompleteElementDetail();
    ~CompleteElementDetail();
    CompleteElementDetail(const CompleteElementDetail& x);
    CompleteElementDetail(CompleteElementDetail&& x);

    CompleteElementDetail& operator=(const CompleteElementDetail& x);
    CompleteElementDetail& operator=(CompleteElementDetail&& x);

    inline void ann_builtin(const AppliedBuiltinMemberAnnotations& ann_builtin) { ann_builtin_ = ann_builtin; }
    inline void ann_builtin(AppliedBuiltinMemberAnnotations&& ann_builtin) { ann_builtin_ = std::move(ann_builtin); }
    inline const AppliedBuiltinMemberAnnotations& ann_builtin() const { return ann_builtin_; }
    inline AppliedBuiltinMemberAnnotations& ann_builtin() { return ann_builtin_; }

    inline void ann_custom(const AppliedAnnotationSeq& ann_custom) { ann_custom_ = ann_custom; }
    inline void ann_custom(AppliedAnnotationSeq&& ann_custom) { ann_custom_ = std::move(ann_custom_); }
    inline const AppliedAnnotationSeq& ann_custom() const { return ann_custom_; }
    inline AppliedAnnotationSeq& ann_custom() { return ann_custom_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteElementDetail& other) const;
private:

    AppliedBuiltinMemberAnnotations ann_builtin_;
    AppliedAnnotationSeq ann_custom_;
};

class CommonCollectionElement final
{
public:
    CommonCollectionElement();
    ~CommonCollectionElement();
    CommonCollectionElement(const CommonCollectionElement& x);
    CommonCollectionElement(CommonCollectionElement&& x);

    CommonCollectionElement& operator=(const CommonCollectionElement& x);
    CommonCollectionElement& operator=(CommonCollectionElement&& x);

    inline void element_flags(const CollectionElementFlag& element_flags) { element_flags_ = element_flags; }
    inline void element_flags(CollectionElementFlag&& element_flags) { element_flags_ = std::move(element_flags); }
    inline const CollectionElementFlag& element_flags() const { return element_flags_; }
    inline CollectionElementFlag& element_flags() { return element_flags_; }
    
    inline void type(const TypeIdentifier& type) { type_ = type; }
    inline void type(TypeIdentifier&& type) { type_ = std::move(type); }
    inline const TypeIdentifier& type() const { return type_; }
    inline TypeIdentifier& type() { return type_; }
    
    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonCollectionElement& other) const;
private:

    CollectionElementFlag element_flags_;
    TypeIdentifier type_;
};

class CompleteCollectionElement
{
public:
    CompleteCollectionElement();
    ~CompleteCollectionElement();
    CompleteCollectionElement(const CompleteCollectionElement& x);
    CompleteCollectionElement(CompleteCollectionElement&& x);

    CompleteCollectionElement& operator=(const CompleteCollectionElement& x);
    CompleteCollectionElement& operator=(CompleteCollectionElement&& x);

    inline void common(const CommonCollectionElement& common) { common_ = common; }
    inline void common(CommonCollectionElement&& common) { common_ = std::move(common); }
    inline const CommonCollectionElement& common() const { return common_; }
    inline CommonCollectionElement& common() { return common_; }

    inline void detail(const CompleteElementDetail& detail) { detail_ = detail; }
    inline void detail(CompleteElementDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteElementDetail& detail() const { return detail_; }
    inline CompleteElementDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteCollectionElement& other) const;
private:

    CommonCollectionElement common_;
    CompleteElementDetail detail_;
};

class MinimalCollectionElement
{
public:
    MinimalCollectionElement();
    ~MinimalCollectionElement();
    MinimalCollectionElement(const MinimalCollectionElement& x);
    MinimalCollectionElement(MinimalCollectionElement&& x);

    MinimalCollectionElement& operator=(const MinimalCollectionElement& x);
    MinimalCollectionElement& operator=(MinimalCollectionElement&& x);

    inline void common(const CommonCollectionElement& common) { common_ = common; }
    inline void common(CommonCollectionElement&& common) { common_ = std::move(common); }
    inline const CommonCollectionElement& common() const { return common_; }
    inline CommonCollectionElement& common() { return common_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalCollectionElement& other) const;
private:

    CommonCollectionElement common_;
};

class CommonCollectionHeader
{
public:
    CommonCollectionHeader();
    ~CommonCollectionHeader();
    CommonCollectionHeader(const CommonCollectionHeader& x);
    CommonCollectionHeader(CommonCollectionHeader&& x);

    CommonCollectionHeader& operator=(const CommonCollectionHeader& x);
    CommonCollectionHeader& operator=(CommonCollectionHeader&& x);

    inline void bound(const LBound& bound) { bound_ = bound; }
    inline void bound(LBound&& bound) { bound_ = std::move(bound); }
    inline const LBound& bound() const { return bound_; }
    inline LBound& bound() { return bound_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonCollectionHeader& other) const;
private:

    LBound bound_;
};

class CompleteCollectionHeader
{
public:
    CompleteCollectionHeader();
    ~CompleteCollectionHeader();
    CompleteCollectionHeader(const CompleteCollectionHeader& x);
    CompleteCollectionHeader(CompleteCollectionHeader&& x);
    
    CompleteCollectionHeader& operator=(const CompleteCollectionHeader& x);
    CompleteCollectionHeader& operator=(CompleteCollectionHeader&& x);

    inline void common(const CommonCollectionHeader& common) { common_ = common; }
    inline void common(CommonCollectionHeader&& common) { common_ = std::move(common); }
    inline const CommonCollectionHeader& common() const { return common_; }
    inline CommonCollectionHeader& common() { return common_; }

    inline void detail(const CompleteTypeDetail& detail) { detail_ = detail; }
    inline void detail(CompleteTypeDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteTypeDetail& detail() const { return detail_; }
    inline CompleteTypeDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteCollectionHeader& other) const;
private:

    CommonCollectionHeader common_;
    CompleteTypeDetail detail_;
};

class MinimalCollectionHeader
{
public:
    MinimalCollectionHeader();
    ~MinimalCollectionHeader();
    MinimalCollectionHeader(const MinimalCollectionHeader& x);
    MinimalCollectionHeader(MinimalCollectionHeader&& x);

    MinimalCollectionHeader& operator=(const MinimalCollectionHeader& x);
    MinimalCollectionHeader& operator=(MinimalCollectionHeader&& x);

    inline void common(const CommonCollectionHeader& common) { common_ = common; }
    inline void common(CommonCollectionHeader&& common) { common_ = std::move(common); }
    inline const CommonCollectionHeader& common() const { return common_; }
    inline CommonCollectionHeader& common() { return common_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalCollectionHeader& other) const;
private:

    CommonCollectionHeader common_;
};

// ----- Collection End -----

// ----- Sequence -----
class CompleteSequenceType
{
public:
    CompleteSequenceType();
    ~CompleteSequenceType();
    CompleteSequenceType(const CompleteSequenceType& x);
    CompleteSequenceType(CompleteSequenceType&& x);

    CompleteSequenceType& operator=(const CompleteSequenceType& x);
    CompleteSequenceType& operator=(CompleteSequenceType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const CompleteCollectionHeader& header) { header_ = header; }
    inline void header(CompleteCollectionHeader&& header) { header_ = std::move(header); }
    inline const CompleteCollectionHeader& header() const { return header_; }
    inline CompleteCollectionHeader& header() { return header_; }

    inline void element(const CompleteCollectionElement& element) { element_ = element; }
    inline void element(CompleteCollectionElement&& element) { element_ = std::move(element); }
    inline const CompleteCollectionElement& element() const { return element_; }
    inline CompleteCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteSequenceType& other) const;
private:

    CollectionTypeFlag collection_flag_;
    CompleteCollectionHeader header_;
    CompleteCollectionElement element_;
};


class MinimalSequenceType
{
public:
    MinimalSequenceType();
    ~MinimalSequenceType();
    MinimalSequenceType(const MinimalSequenceType& x);
    MinimalSequenceType(MinimalSequenceType&& x);

    MinimalSequenceType& operator=(const MinimalSequenceType& x);
    MinimalSequenceType& operator=(MinimalSequenceType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const MinimalCollectionHeader& header) { header_ = header; }
    inline void header(MinimalCollectionHeader&& header) { header_ = std::move(header); }
    inline const MinimalCollectionHeader& header() const { return header_; }
    inline MinimalCollectionHeader& header() { return header_; }

    inline void element(const MinimalCollectionElement& element) { element_ = element; }
    inline void element(MinimalCollectionElement&& element) { element_ = std::move(element); }
    inline const MinimalCollectionElement& element() const { return element_; }
    inline MinimalCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalSequenceType& other) const;
private:

    CollectionTypeFlag collection_flag_;
    MinimalCollectionHeader header_;
    MinimalCollectionElement element_;
};

// ----- Sequence End -----

class CommonArrayHeader
{
public:
    CommonArrayHeader();
    ~CommonArrayHeader();
    CommonArrayHeader(const CommonArrayHeader& x);
    CommonArrayHeader(CommonArrayHeader&& x);

    CommonArrayHeader& operator=(const CommonArrayHeader&  x);
    CommonArrayHeader& operator=(CommonArrayHeader&& x);

    inline void bound_seq(const LBoundSeq& bound_seq) { bound_seq_ = bound_seq; }
    inline void bound_seq(LBoundSeq&& bound_seq) { bound_seq_ = std::move(bound_seq); }
    inline const LBoundSeq& bound_seq() const { return bound_seq_; }
    inline LBoundSeq& bound_seq() { return bound_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonArrayHeader& other) const;
private:
    LBoundSeq bound_seq_;
};

class CompleteArrayHeader
{
public:
    CompleteArrayHeader();
    ~CompleteArrayHeader();
    CompleteArrayHeader(const CompleteArrayHeader& x);
    CompleteArrayHeader(CompleteArrayHeader&& x);

    CompleteArrayHeader& operator=(const CompleteArrayHeader& x);
    CompleteArrayHeader& operator=(CompleteArrayHeader&& x);

    inline void common(const CommonArrayHeader& common) { common_ = common; }
    inline void common(CommonArrayHeader&& common) { common_ = std::move(common); }
    inline const CommonArrayHeader& common() const { return common_; }
    inline CommonArrayHeader& common() { return common_; }

    inline void detail(const CompleteTypeDetail& detail) { detail_ = detail; }
    inline void detail(CompleteTypeDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteTypeDetail& detail() const { return detail_; }
    inline CompleteTypeDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteArrayHeader& other) const;
private:
    CommonArrayHeader common_;
    CompleteTypeDetail detail_;
};

class MinimalArrayHeader
{
public:
    MinimalArrayHeader();
    ~MinimalArrayHeader();
    MinimalArrayHeader(const MinimalArrayHeader& x);
    MinimalArrayHeader(MinimalArrayHeader&& x);

    MinimalArrayHeader& operator=(const MinimalArrayHeader& x);
    MinimalArrayHeader& operator=(MinimalArrayHeader&& x);

    inline void common(const CommonArrayHeader& common) { common_ = common; }
    inline void common(CommonArrayHeader&& common) { common_ = std::move(common); }
    inline const CommonArrayHeader& common() const { return common_; }
    inline CommonArrayHeader& common() { return common_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalArrayHeader& other) const;
private:
    CommonArrayHeader common_;
};

class CompleteArrayType
{
public:
    CompleteArrayType();
    ~CompleteArrayType();
    CompleteArrayType(const CompleteArrayType& x);
    CompleteArrayType(CompleteArrayType&& x);

    CompleteArrayType& operator=(const CompleteArrayType& x);
    CompleteArrayType& operator=(CompleteArrayType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const CompleteArrayHeader& header) { header_ = header; }
    inline void header(CompleteArrayHeader&& header) { header_ = std::move(header); }
    inline const CompleteArrayHeader& header() const { return header_; }
    inline CompleteArrayHeader& header() { return header_; }

    inline void element(const CompleteCollectionElement& element) { element_ = element; }
    inline void element(CompleteCollectionElement&& element) { element_ = std::move(element); }
    inline const CompleteCollectionElement& element() const { return element_; }
    inline CompleteCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteArrayType& other) const;
private:
    CollectionTypeFlag collection_flag_;
    CompleteArrayHeader header_;
    CompleteCollectionElement element_;
};

class MinimalArrayType
{
public:
    MinimalArrayType();
    ~MinimalArrayType();
    MinimalArrayType(const MinimalArrayType& x);
    MinimalArrayType(MinimalArrayType&& x);

    MinimalArrayType& operator=(const MinimalArrayType& x);
    MinimalArrayType& operator=(MinimalArrayType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const MinimalArrayHeader& header) { header_ = header; }
    inline void header(MinimalArrayHeader&& header) { header_ = std::move(header); }
    inline const MinimalArrayHeader& header() const { return header_; }
    inline MinimalArrayHeader& header() { return header_; }

    inline void element(const MinimalCollectionElement& element) { element_ = element; }
    inline void element(MinimalCollectionElement&& element) { element_ = std::move(element); }
    inline const MinimalCollectionElement& element() const { return element_; }
    inline MinimalCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalArrayType& other) const;
private:
    CollectionTypeFlag collection_flag_;
    MinimalArrayHeader header_;
    MinimalCollectionElement element_;
};

// ----- Map -----

class CompleteMapType final
{
public:
    CompleteMapType();
    ~CompleteMapType();
    CompleteMapType(const CompleteMapType& x);
    CompleteMapType(CompleteMapType&& x);

    CompleteMapType& operator=(const CompleteMapType& x);
    CompleteMapType& operator=(CompleteMapType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const CompleteCollectionHeader& header) { header_ = header; }
    inline void header(CompleteCollectionHeader&& header) { header_ = std::move(header); }
    inline const CompleteCollectionHeader& header() const { return header_; }
    inline CompleteCollectionHeader& header() { return header_; }

    inline void key(const CompleteCollectionElement& key) { key_ = key; }
    inline void key(CompleteCollectionElement&& key) { key_ = std::move(key); }
    inline const CompleteCollectionElement& key() const { return key_; }
    inline CompleteCollectionElement& key() { return key_; }

    inline void element(const CompleteCollectionElement& element) { element_ = element; }
    inline void element(CompleteCollectionElement&& element) { element_ = std::move(element); }
    inline const CompleteCollectionElement& element() const { return element_; }
    inline CompleteCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteMapType& other) const;
private:

    CollectionTypeFlag collection_flag_;
    CompleteCollectionHeader header_;
    CompleteCollectionElement key_;
    CompleteCollectionElement element_;
};

class MinimalMapType final
{
public:
    MinimalMapType();
    ~MinimalMapType();
    MinimalMapType(const MinimalMapType& x);
    MinimalMapType(MinimalMapType&& x);

    MinimalMapType& operator=(const MinimalMapType& x);
    MinimalMapType& operator=(MinimalMapType&& x);

    inline void collection_flag(const CollectionTypeFlag& collection_flag) { collection_flag_ = collection_flag; }
    inline void collection_flag(CollectionTypeFlag&& collection_flag) { collection_flag_ = std::move(collection_flag); }
    inline const CollectionTypeFlag& collection_flag() const { return collection_flag_; }
    inline CollectionTypeFlag& collection_flag() { return collection_flag_; }

    inline void header(const MinimalCollectionHeader& header) { header_ = header; }
    inline void header(MinimalCollectionHeader&& header) { header_ = std::move(header); }
    inline const MinimalCollectionHeader& header() const { return header_; }
    inline MinimalCollectionHeader& header() { return header_; }

    inline void key(const MinimalCollectionElement& key) { key_ = key; }
    inline void key(MinimalCollectionElement&& key) { key_ = std::move(key); }
    inline const MinimalCollectionElement& key() const { return key_; }
    inline MinimalCollectionElement& key() { return key_; }

    inline void element(const MinimalCollectionElement& element) { element_ = element; }
    inline void element(MinimalCollectionElement&& element) { element_ = std::move(element); }
    inline const MinimalCollectionElement& element() const { return element_; }
    inline MinimalCollectionElement& element() { return element_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalMapType& other) const;
private:
    CollectionTypeFlag collection_flag_;
    MinimalCollectionHeader header_;
    MinimalCollectionElement key_;
    MinimalCollectionElement element_;
};

// ----- Map End -----

// ----- Enumeration -----

typedef uint16_t BitBound;

class CommonEnumeratedLiteral
{
public:
    CommonEnumeratedLiteral();
    ~CommonEnumeratedLiteral();
    CommonEnumeratedLiteral(const CommonEnumeratedLiteral& x);
    CommonEnumeratedLiteral(CommonEnumeratedLiteral&& x);

    CommonEnumeratedLiteral& operator=(const CommonEnumeratedLiteral& x);
    CommonEnumeratedLiteral& operator=(CommonEnumeratedLiteral&& x);

    inline void value(const int32_t& value) { value_ = value; }
    inline void value(int32_t&& value) { value_ = std::move(value); }
    inline const int32_t& value() const { return value_; }
    inline int32_t& value() { return value_; }

    inline void flags(const EnumeratedLiteralFlag& flags) { flags_ = flags; }
    inline void flags(EnumeratedLiteralFlag&& flags) { flags_ = std::move(flags); }
    inline const EnumeratedLiteralFlag& flags() const { return flags_; }
    inline EnumeratedLiteralFlag& flags() { return flags_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonEnumeratedLiteral& other) const;
private:

    int32_t value_;
    EnumeratedLiteralFlag flags_;
};

class CompleteEnumeratedLiteral
{
public:
    CompleteEnumeratedLiteral();
    ~CompleteEnumeratedLiteral();
    CompleteEnumeratedLiteral(const CompleteEnumeratedLiteral& x);
    CompleteEnumeratedLiteral(CompleteEnumeratedLiteral&& x);

    CompleteEnumeratedLiteral& operator=(const CompleteEnumeratedLiteral& x);
    CompleteEnumeratedLiteral& operator=(CompleteEnumeratedLiteral&& x);

    inline void common(const CommonEnumeratedLiteral& common) { common_ = common; }
    inline void common(CommonEnumeratedLiteral&& common) { common_ = std::move(common); }
    inline const CommonEnumeratedLiteral& common() const { return common_; }
    inline CommonEnumeratedLiteral& common() { return common_; }

    inline void detail(const CompleteMemberDetail& detail) { detail_ = detail; }
    inline void detail(CompleteMemberDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteMemberDetail& detail() const { return detail_; }
    inline CompleteMemberDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteEnumeratedLiteral& other) const;
private:

    CommonEnumeratedLiteral common_;
    CompleteMemberDetail detail_;
};

typedef std::vector<CompleteEnumeratedLiteral> CompleteEnumeratedLiteralSeq;

class MinimalEnumeratedLiteral
{
public:
    MinimalEnumeratedLiteral();
    ~MinimalEnumeratedLiteral();
    MinimalEnumeratedLiteral(const MinimalEnumeratedLiteral& x);
    MinimalEnumeratedLiteral(MinimalEnumeratedLiteral&& x);

    MinimalEnumeratedLiteral& operator=(const MinimalEnumeratedLiteral& x);
    MinimalEnumeratedLiteral& operator=(MinimalEnumeratedLiteral&& x);

    inline void common(const CommonEnumeratedLiteral& common) { common_ = common; }
    inline void common(CommonEnumeratedLiteral&& common) { common_ = std::move(common); }
    inline const CommonEnumeratedLiteral& common() const { return common_; }
    inline CommonEnumeratedLiteral& common() { return common_; }

    inline void detail(const MinimalMemberDetail& detail) { detail_ = detail; }
    inline void detail(MinimalMemberDetail&& detail) { detail_ = std::move(detail); }
    inline const MinimalMemberDetail& detail() const { return detail_; }
    inline MinimalMemberDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalEnumeratedLiteral& other) const;
private:

    CommonEnumeratedLiteral common_;
    MinimalMemberDetail detail_;
};

typedef std::vector<MinimalEnumeratedLiteral> MinimalEnumeratedLiteralSeq;

class CommonEnumeratedHeader final
{
public:
    CommonEnumeratedHeader();
    ~CommonEnumeratedHeader();
    CommonEnumeratedHeader(const CommonEnumeratedHeader& x);
    CommonEnumeratedHeader(CommonEnumeratedHeader&& x);

    CommonEnumeratedHeader& operator=(const CommonEnumeratedHeader& x);
    CommonEnumeratedHeader& operator=(CommonEnumeratedHeader&& x);

    inline void bit_bound(const BitBound& bit_bound) { bit_bound_ = bit_bound; }
    inline void bit_bound(BitBound&& bit_bound) { bit_bound_ = std::move(bit_bound); }
    inline const BitBound& bit_bound() const { return bit_bound_; }
    inline BitBound& bit_bound() { return bit_bound_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonEnumeratedHeader& other) const;
private:

    BitBound bit_bound_;
};

class CompleteEnumeratedHeader
{
public:
    CompleteEnumeratedHeader();
    ~CompleteEnumeratedHeader();
    CompleteEnumeratedHeader(const CompleteEnumeratedHeader& x);
    CompleteEnumeratedHeader(CompleteEnumeratedHeader&& x);

    CompleteEnumeratedHeader& operator=(const CompleteEnumeratedHeader& x);
    CompleteEnumeratedHeader& operator=(CompleteEnumeratedHeader&& x);

    inline void common(const CommonEnumeratedHeader& common) { common_ = common; }
    inline void common(CommonEnumeratedHeader&& common) { common_ = std::move(common); }
    inline const CommonEnumeratedHeader& common() const { return common_; }
    inline CommonEnumeratedHeader& common() { return common_; }

    inline void detail(const CompleteTypeDetail& detail) { detail_ = detail; }
    inline void detail(CompleteTypeDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteTypeDetail& detail() const { return detail_; }
    inline CompleteTypeDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteEnumeratedHeader& other) const;
private:

    CommonEnumeratedHeader common_;
    CompleteTypeDetail detail_;
};

class MinimalEnumeratedHeader
{
public:
    MinimalEnumeratedHeader();
    ~MinimalEnumeratedHeader();
    MinimalEnumeratedHeader(const MinimalEnumeratedHeader& x);
    MinimalEnumeratedHeader(MinimalEnumeratedHeader&& x);

    MinimalEnumeratedHeader& operator=(const MinimalEnumeratedHeader& x);
    MinimalEnumeratedHeader& operator=(MinimalEnumeratedHeader&& x);

    inline void common(const CommonEnumeratedHeader& common) { common_ = common; }
    inline void common(CommonEnumeratedHeader&& common) { common_ = std::move(common); }
    inline const CommonEnumeratedHeader& common() const { return common_; }
    inline CommonEnumeratedHeader& common() { return common_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalEnumeratedHeader& other) const;
private:

    CommonEnumeratedHeader common_;
};

class CompleteEnumeratedType
{
public:
    CompleteEnumeratedType();
    ~CompleteEnumeratedType();
    CompleteEnumeratedType(const CompleteEnumeratedType& x);
    CompleteEnumeratedType(CompleteEnumeratedType&& x);

    CompleteEnumeratedType& operator=(const CompleteEnumeratedType& x);
    CompleteEnumeratedType& operator=(CompleteEnumeratedType&& x);

    inline void enum_flags(const EnumTypeFlag& enum_flags) { enum_flags_ = enum_flags; }
    inline void enum_flags(EnumTypeFlag&& enum_flags) { enum_flags_ = std::move(enum_flags); }
    inline const EnumTypeFlag& enum_flags() const { return enum_flags_; }
    inline EnumTypeFlag& enum_flags() { return enum_flags_; }

    inline void header(const CompleteEnumeratedHeader& header) { header_ = header; }
    inline void header(CompleteEnumeratedHeader&& header) { header_ = std::move(header); }
    inline const CompleteEnumeratedHeader& header() const { return header_; }
    inline CompleteEnumeratedHeader& header() { return header_; }

    inline void literal_seq(const CompleteEnumeratedLiteralSeq& literal_seq) { literal_seq_ = literal_seq; }
    inline void literal_seq(CompleteEnumeratedLiteralSeq&& literal_seq) { literal_seq_ = std::move(literal_seq); }
    inline const CompleteEnumeratedLiteralSeq& literal_seq() const { return literal_seq_; }
    inline CompleteEnumeratedLiteralSeq& literal_seq() { return literal_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);
    bool operator==(const CompleteEnumeratedType& other) const;
private:

    EnumTypeFlag enum_flags_;
    CompleteEnumeratedHeader header_;
    CompleteEnumeratedLiteralSeq literal_seq_;
};

class MinimalEnumeratedType
{
public:
    MinimalEnumeratedType();
    ~MinimalEnumeratedType();
    MinimalEnumeratedType(const MinimalEnumeratedType& x);
    MinimalEnumeratedType(MinimalEnumeratedType&& x);

    MinimalEnumeratedType& operator=(const MinimalEnumeratedType& x);
    MinimalEnumeratedType& operator=(MinimalEnumeratedType&& x);

    inline void enum_flags(const EnumTypeFlag& enum_flags) { enum_flags_ = enum_flags; }
    inline void enum_flags(EnumTypeFlag&& enum_flags) { enum_flags_ = std::move(enum_flags); }
    inline const EnumTypeFlag& enum_flags() const { return enum_flags_; }
    inline EnumTypeFlag& enum_flags() { return enum_flags_; }

    inline void header(const MinimalEnumeratedHeader& header) { header_ = header; }
    inline void header(MinimalEnumeratedHeader&& header) { header_ = std::move(header); }
    inline const MinimalEnumeratedHeader& header() const { return header_; }
    inline MinimalEnumeratedHeader& header() { return header_; }

    inline void literal_seq(const MinimalEnumeratedLiteralSeq& literal_seq) { literal_seq_ = literal_seq; }
    inline void literal_seq(MinimalEnumeratedLiteralSeq&& literal_seq) { literal_seq_ = std::move(literal_seq); }
    inline const MinimalEnumeratedLiteralSeq& literal_seq() const { return literal_seq_; }
    inline MinimalEnumeratedLiteralSeq& literal_seq() { return literal_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalEnumeratedType& other) const;
private:

    EnumTypeFlag enum_flags_;
    MinimalEnumeratedHeader header_;
    MinimalEnumeratedLiteralSeq literal_seq_;
};

// ----- Bitmask ------

class CommonBitflag final
{
public:
    CommonBitflag();
    ~CommonBitflag();
    CommonBitflag(const CommonBitflag& x);
    CommonBitflag(CommonBitflag&& x);

    CommonBitflag& operator=(const CommonBitflag& x);
    CommonBitflag& operator=(CommonBitflag&& x);

    inline void position(const uint16_t& position) { position_ = position; }
    inline void position(uint16_t&& position) { position_ = std::move(position); }
    inline const uint16_t& position() const { return position_; }
    inline uint16_t& position() { return position_; }

    inline void flags(const BitflagFlag& flags) { flags_ = flags; }
    inline void flags(BitflagFlag&& flags) { flags_ = std::move(flags); }
    inline const BitflagFlag& flags() const { return flags_; }
    inline BitflagFlag& flags() { return flags_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonBitflag& other) const;
private:

    uint16_t position_;
    BitflagFlag flags_;
};


class CompleteBitflag
{
public:
    CompleteBitflag();
    ~CompleteBitflag();
    CompleteBitflag(const CompleteBitflag& x);
    CompleteBitflag(CompleteBitflag&& x);

    CompleteBitflag& operator=(const CompleteBitflag& x);
    CompleteBitflag& operator=(CompleteBitflag&& x);

    inline void common(const CommonBitflag& common) { common_ = common; }
    inline void common(CommonBitflag&& common) { common_ = std::move(common); }
    inline const CommonBitflag& common() const { return common_; }
    inline CommonBitflag& common() { return common_; }

    inline void detail(const CompleteMemberDetail& detail) { detail_ = detail; }
    inline void detail(CompleteMemberDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteMemberDetail& detail() const { return detail_; }
    inline CompleteMemberDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteBitflag& other) const;

private:

    CommonBitflag common_;
    CompleteMemberDetail detail_;
};

typedef std::vector<CompleteBitflag> CompleteBitflagSeq;

class MinimalBitflag
{
public:
    MinimalBitflag();
    ~MinimalBitflag();
    MinimalBitflag(const MinimalBitflag& x);
    MinimalBitflag(MinimalBitflag&& x);

    MinimalBitflag& operator=(const MinimalBitflag& x);
    MinimalBitflag& operator=(MinimalBitflag&& x);

    inline void common(const CommonBitflag& common) { common_ = common; }
    inline void common(CommonBitflag&& common) { common_ = std::move(common); }
    inline const CommonBitflag& common() const { return common_; }
    inline CommonBitflag& common() { return common_; }

    inline void detail(const MinimalMemberDetail& detail) { detail_ = detail; }
    inline void detail(MinimalMemberDetail&& detail) { detail_ = std::move(detail); }
    inline const MinimalMemberDetail& detail() const { return detail_; }
    inline MinimalMemberDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalBitflag& other) const;
private:

    CommonBitflag common_;
    MinimalMemberDetail detail_;
};

typedef std::vector<MinimalBitflag> MinimalBitflagSeq;

class CommonBitmaskHeader final
{
public:
    CommonBitmaskHeader();
    ~CommonBitmaskHeader();
    CommonBitmaskHeader(const CommonBitmaskHeader& x);
    CommonBitmaskHeader(CommonBitmaskHeader&& x);

    CommonBitmaskHeader& operator=(const CommonBitmaskHeader& x);
    CommonBitmaskHeader& operator=(CommonBitmaskHeader&& x);

    inline void bit_bound(const BitBound& bit_bound) { bit_bound_ = bit_bound; }
    inline void bit_bound(BitBound&& bit_bound) { bit_bound_ = std::move(bit_bound); }
    inline const BitBound& bit_bound() const { return bit_bound_; }
    inline BitBound& bit_bound() { return bit_bound_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonBitmaskHeader& other) const;
private:

    BitBound bit_bound_;
};
typedef CompleteEnumeratedHeader CompleteBitmaskHeader;

typedef MinimalEnumeratedHeader MinimalBitmaskHeader;

class CompleteBitmaskType
{
public:
    CompleteBitmaskType();
    ~CompleteBitmaskType();
    CompleteBitmaskType(const CompleteBitmaskType& x);
    CompleteBitmaskType(CompleteBitmaskType&& x);

    CompleteBitmaskType& operator=(const CompleteBitmaskType& x);
    CompleteBitmaskType& operator=(CompleteBitmaskType&& x);

    inline void bitmask_flags(const BitmaskTypeFlag& bitmask_flags) { bitmask_flags_ = bitmask_flags; }
    inline void bitmask_flags(BitmaskTypeFlag&& bitmask_flags) { bitmask_flags_ = std::move(bitmask_flags); }
    inline const BitmaskTypeFlag& bitmask_flags() const { return bitmask_flags_; }
    inline BitmaskTypeFlag& bitmask_flags() { return bitmask_flags_; }

    inline void header(CompleteBitmaskHeader& header) { header_ = header; }
    inline void header(CompleteBitmaskHeader&& header) { header_ = std::move(header); }
    inline const CompleteBitmaskHeader& header() const { return header_; }
    inline CompleteBitmaskHeader& header() { return header_; }

    inline void flag_seq(const CompleteBitflagSeq& flag_seq) { flag_seq_ == flag_seq; }
    inline void flag_seq(CompleteBitflagSeq&& flag_seq) { flag_seq_ = std::move(flag_seq); }
    inline const CompleteBitflagSeq& flag_seq() const { return flag_seq_; }
    inline CompleteBitflagSeq& flag_seq() { return flag_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteBitmaskType& other) const;
private:

    BitmaskTypeFlag bitmask_flags_;
    CompleteBitmaskHeader header_;
    CompleteBitflagSeq flag_seq_;
};

class MinimalBitmaskType
{
public:
    MinimalBitmaskType();
    ~MinimalBitmaskType();
    MinimalBitmaskType(const MinimalBitmaskType& x);
    MinimalBitmaskType(MinimalBitmaskType&& x);

    MinimalBitmaskType& operator=(const MinimalBitmaskType& x);
    MinimalBitmaskType& operator=(MinimalBitmaskType&& x);

    inline void bitmask_flags(const BitmaskTypeFlag& bitmask_flags) { bitmask_flags_ = bitmask_flags; }
    inline void bitmask_flags(BitmaskTypeFlag&& bitmask_flags) { bitmask_flags_ = std::move(bitmask_flags); }
    inline const BitmaskTypeFlag& bitmask_flags() const { return bitmask_flags_; }
    inline BitmaskTypeFlag& bitmask_flags() { return bitmask_flags_; }

    inline void header(MinimalBitmaskHeader& header) { header_ = header; }
    inline void header(MinimalBitmaskHeader&& header) { header_ = std::move(header); }
    inline const MinimalBitmaskHeader& header() const { return header_; }
    inline MinimalBitmaskHeader& header() { return header_; }

    inline void flag_seq(const MinimalBitflagSeq& flag_seq) { flag_seq_ == flag_seq; }
    inline void flag_seq(MinimalBitflagSeq&& flag_seq) { flag_seq_ = std::move(flag_seq); }
    inline const MinimalBitflagSeq& flag_seq() const { return flag_seq_; }
    inline MinimalBitflagSeq& flag_seq() { return flag_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalBitmaskType& other) const;
private:

    BitmaskTypeFlag bitmask_flags_;
    MinimalBitmaskHeader header_;
    MinimalBitflagSeq flag_seq_;
};

// ----- Bitmask End -----

// ----- Bitset -----

class CommonBitfield final
{
public:
    CommonBitfield();
    ~CommonBitfield();
    CommonBitfield(const CommonBitfield& x);
    CommonBitfield(CommonBitfield&& x);

    CommonBitfield& operator=(const CommonBitfield& x);
    CommonBitfield& operator=(CommonBitfield&& x);

    inline void position(const uint16_t& position) { position_ = position; }
    inline void position(uint16_t&& position) { position_ = std::move(position); }
    inline const uint16_t& position() const { return position_; }
    inline uint16_t& position() { return position_; }

    inline void flags(const BitsetMemberFlag& flags) { flags_ = flags; }
    inline void flags(BitsetMemberFlag&& flags) { flags_ = std::move(flags); }
    inline const BitsetMemberFlag& flags() const { return flags_; }
    inline BitsetMemberFlag& flags() { return flags_; }

    inline void bitcount(const octet& bitcount) { bitcount_ = bitcount; }
    inline void bitcount(octet&& bitcount) { bitcount_ = std::move(bitcount); }
    inline const octet& bitcount() const { return bitcount_; }
    inline octet& bitcount() { return bitcount_; }

    inline void holder_type(const TypeKind& holder_type) { holder_type_ = holder_type; }
    inline void holder_type(TypeKind&& holder_type) { holder_type_ = std::move(holder_type); }
    inline const TypeKind& holder_type() const { return holder_type_; }
    inline TypeKind& holder_type() { return holder_type_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CommonBitfield& other) const;
private:

    uint16_t position_;
    BitsetMemberFlag flags_;
    octet bitcount_;
    TypeKind holder_type_;
};

class CompleteBitfield
{
public:
    CompleteBitfield();
    ~CompleteBitfield();
    CompleteBitfield(const CompleteBitfield& x);
    CompleteBitfield(CompleteBitfield&& x);

    CompleteBitfield& operator=(const CompleteBitfield& x);
    CompleteBitfield& operator=(CompleteBitfield&& x);

    inline void common(const CommonBitfield& common) { common_ = common; }
    inline void common(CommonBitfield&& common) { common_ = std::move(common); }
    inline const CommonBitfield& common() const { return common_; }
    inline CommonBitfield& common() { return common_; }

    inline void detail(const CompleteMemberDetail& detail) { detail_ = detail; }
    inline void detail(CompleteMemberDetail&& detail) { detail_ == std::move(detail); }
    inline const CompleteMemberDetail& detail() const { return detail_; }
    inline CompleteMemberDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteBitfield& other) const;
private:

    CommonBitfield common_;
    CompleteMemberDetail detail_;
};

typedef std::vector<CompleteBitfield> CompleteBitfieldSeq;

class MinimalBitfield
{
public:
    MinimalBitfield();
    ~MinimalBitfield();
    MinimalBitfield(const MinimalBitfield& x);
    MinimalBitfield(MinimalBitfield&& x);

    MinimalBitfield& operator=(const MinimalBitfield& x);
    MinimalBitfield& operator=(MinimalBitfield&& x);

    inline void common(const CommonBitfield& common) { common_ = common; }
    inline void common(CommonBitfield&& common) { common_ = std::move(common); }
    inline const CommonBitfield& common() const { return common_; }
    inline CommonBitfield& common() { return common_; }

    inline void name_hash(const NameHash& name_hash) { name_hash_ = name_hash; }
    inline void name_hash(NameHash&& name_hash) { name_hash_ = std::move(name_hash); }
    inline const NameHash& name_hash() const { return name_hash_; }
    inline NameHash& name_hash() { return name_hash_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalBitfield& other) const;
private:

    CommonBitfield common_;
    NameHash name_hash_;
};

typedef std::vector<MinimalBitfield> MinimalBitfieldSeq;

class CompleteBitsetHeader
{
public:
    CompleteBitsetHeader();
    ~CompleteBitsetHeader();
    CompleteBitsetHeader(const CompleteBitsetHeader& x);
    CompleteBitsetHeader(CompleteBitsetHeader&& x);

    CompleteBitsetHeader& operator=(const CompleteBitsetHeader& x);
    CompleteBitsetHeader& operator=(CompleteBitsetHeader&& x);

    inline void base_type(const TypeIdentifier& base_type) { base_type_ = base_type_; }
    inline void base_type(TypeIdentifier&& base_type) { base_type_ = std::move(base_type_); }
    inline const TypeIdentifier& base_type() const { return base_type_; }
    inline TypeIdentifier& base_type() { return base_type_; };

    inline void detail(const CompleteTypeDetail& detail) { detail_ = detail; }
    inline void detail(CompleteTypeDetail&& detail) { detail_ = std::move(detail); }
    inline const CompleteTypeDetail& detail() const { return detail_; }
    inline CompleteTypeDetail& detail() { return detail_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteBitsetHeader& other) const;
private:

    TypeIdentifier base_type_;
    CompleteTypeDetail detail_;
};


class MinimalBitsetHeader
{
public:
    MinimalBitsetHeader();
    ~MinimalBitsetHeader();
    MinimalBitsetHeader(const MinimalBitsetHeader& x);
    MinimalBitsetHeader(MinimalBitsetHeader&& x);

    MinimalBitsetHeader& operator=(const MinimalBitsetHeader& x);
    MinimalBitsetHeader& operator=(MinimalBitsetHeader&& x);

    inline void base_type(const TypeIdentifier& base_type) { base_type_ = base_type_; }
    inline void base_type(TypeIdentifier&& base_type) { base_type_ = std::move(base_type_); }
    inline const TypeIdentifier& base_type() const { return base_type_; }
    inline TypeIdentifier& base_type() { return base_type_; };

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalBitsetHeader& other) const;
private:

    TypeIdentifier base_type_;
};

class CompleteBitsetType
{
public:
    CompleteBitsetType();
    ~CompleteBitsetType();
    CompleteBitsetType(const CompleteBitsetType& x);
    CompleteBitsetType(CompleteBitsetType&& x);

    CompleteBitsetType& operator=(const CompleteBitsetType& x);
    CompleteBitsetType& operator=(CompleteBitsetType&& x);

    inline void bitset_flags(const BitsetTypeFlag& bitset_flags) { bitset_flags_ = bitset_flags; }
    inline void bitset_flags(BitsetTypeFlag&& bitset_flags) { bitset_flags_ = std::move(bitset_flags); }
    inline const BitsetTypeFlag& bitset_flags() const { return bitset_flags_; }
    inline BitsetTypeFlag& bitset_flags() { return bitset_flags_; }

    inline void header(const CompleteBitsetHeader& header) { header_ = header; }
    inline void header(CompleteBitsetHeader&& header) { header_ = std::move(header); }
    inline const CompleteBitsetHeader& header() const { return header_; }
    inline CompleteBitsetHeader& header() { return header_; }

    inline void field_seq(const CompleteBitfieldSeq& field_seq) { field_seq_ = field_seq; }
    inline void field_seq(CompleteBitfieldSeq&& field_seq) { field_seq_ = std::move(field_seq); }
    inline const CompleteBitfieldSeq& field_seq() const { return field_seq_; }
    inline CompleteBitfieldSeq& field_seq() { return field_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const CompleteBitsetType& other) const;
private:

    BitsetTypeFlag bitset_flags_;
    CompleteBitsetHeader header_;
    CompleteBitfieldSeq field_seq_;
};

class MinimalBitsetType
{
public:
    MinimalBitsetType();
    ~MinimalBitsetType();
    MinimalBitsetType(const MinimalBitsetType& x);
    MinimalBitsetType(MinimalBitsetType&& x);

    MinimalBitsetType& operator=(const MinimalBitsetType& x);
    MinimalBitsetType& operator=(MinimalBitsetType&& x);

    inline void bitset_flags(const BitsetTypeFlag& bitset_flags) { bitset_flags_ = bitset_flags; }
    inline void bitset_flags(BitsetTypeFlag&& bitset_flags) { bitset_flags_ = std::move(bitset_flags); }
    inline const BitsetTypeFlag& bitset_flags() const { return bitset_flags_; }
    inline BitsetTypeFlag& bitset_flags() { return bitset_flags_; }

    inline void header(const MinimalBitsetHeader& header) { header_ = header; }
    inline void header(MinimalBitsetHeader&& header) { header_ = std::move(header); }
    inline const MinimalBitsetHeader& header() const { return header_; }
    inline MinimalBitsetHeader& header() { return header_; }

    inline void field_seq(const MinimalBitfieldSeq& field_seq) { field_seq_ = field_seq; }
    inline void field_seq(MinimalBitfieldSeq&& field_seq) { field_seq_ = std::move(field_seq); }
    inline const MinimalBitfieldSeq& field_seq() const { return field_seq_; }
    inline MinimalBitfieldSeq& field_seq() { return field_seq_; }

    DdsCdr& serialize(DdsCdr& cdr) const;
    DdsCdr& deserialize(DdsCdr& cdr);

    bool operator==(const MinimalBitsetType& other) const;
private:

    BitsetTypeFlag bitset_flags_;
    MinimalBitsetHeader header_;
    MinimalBitfieldSeq field_seq_;
};

class CompleteExtendedType
{
private:
};

class MinimalExtendedType
{
private:
};


class CompleteTypeObject final
{
public:

    CompleteTypeObject();
    ~CompleteTypeObject();
    CompleteTypeObject(const CompleteTypeObject& x);
    CompleteTypeObject(CompleteTypeObject&& x);
    CompleteTypeObject& operator=(const CompleteTypeObject& x);
    CompleteTypeObject& operator=(CompleteTypeObject&& x);

    inline void set_d(octet __d) { d_ = __d; }
    inline octet get_d() const { return d_; }
    inline octet& get_d() { return d_; }

    inline void alias_type(CompleteAliasType _alias_type)
    {
        alias_type_ = _alias_type;
        d_ = TK_ALIAS;
    }

    inline const CompleteAliasType& alias_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_ALIAS:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return alias_type_;
    }

    inline CompleteAliasType& alias_type()
    {
        bool b = false;

        switch(d_)
        {
            case TK_ALIAS:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return alias_type_;
    }

    inline void annotation_type(CompleteAnnotationType _annotation_type)
    {
        annotation_type_ = _annotation_type;
        d_ = TK_ANNOTATION;
    }

    inline const CompleteAnnotationType& annotation_type() const
    {
        bool b = false;

        switch(d_)
        {
            case TK_ANNOTATION:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return annotation_type_;
    }

    inline CompleteAnnotationType& annotation_type()
    {
        bool b = false;

        switch(d_)
        {
            case TK_ANNOTATION:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return annotation_type_;
    }

    inline void struct_type(CompleteStructType _struct_type)
    {
        struct_type_ = _struct_type;
        d_ = TK_STRUCTURE;
    }

    inline const CompleteStructType& struct_type() const
    {
        bool b = false;

        switch(d_)
        {
            case TK_STRUCTURE:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return struct_type_;
    }

    inline CompleteStructType& struct_type()
    {
        bool b = false;

        switch(d_)
        {
            case TK_STRUCTURE:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return struct_type_;
    }

    inline void union_type(CompleteUnionType _union_type)
    {
        union_type_ = _union_type;
        d_ = TK_UNION;
    }
    
    inline const CompleteUnionType& union_type() const
    {
        bool b = false;

        switch(d_)
        {
            case TK_UNION:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return union_type_;
    }

    inline CompleteUnionType& union_type()
    {
        bool b = false;

        switch(d_)
        {
            case TK_UNION:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return union_type_;
    }

    inline void bitset_type(CompleteBitsetType _bitset_type)
    {
        bitset_type_ = _bitset_type;
        d_ = TK_BITSET;
    }

    inline const CompleteBitsetType& bitset_type() const
    {
        bool b = false;

        switch(d_)
        {
            case TK_BITSET:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return bitset_type_;
    }

    inline CompleteBitsetType& bitset_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_BITSET:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return bitset_type_;
    }

    inline void sequence_type(CompleteSequenceType _sequence_type)
    {
        sequence_type_ = _sequence_type;
        d_ = TK_SEQUENCE;
    }
    
    inline const CompleteSequenceType& sequence_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_SEQUENCE:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return sequence_type_;
    }

    inline CompleteSequenceType& sequence_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_SEQUENCE:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return sequence_type_;
    }

    inline void array_type(CompleteArrayType _array_type)
    {
       array_type_ = _array_type;
        d_ = TK_ARRAY;
    }

    inline const CompleteArrayType& array_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_ARRAY:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return array_type_;
    }

    inline CompleteArrayType& array_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_ARRAY:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return array_type_;
    }

    inline void map_type(CompleteMapType _map_type)
    {
        map_type_ = _map_type;
        d_ = TK_MAP;
    }
    
    inline const CompleteMapType& map_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_MAP:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return map_type_;
    }

    inline CompleteMapType& map_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_MAP:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return map_type_;
    }

    inline void enumerated_type(CompleteEnumeratedType _enumerated_type)
    {
        enumerated_type_ = _enumerated_type;
        d_ = TK_ENUM;
    }
    
    inline const CompleteEnumeratedType& enumerated_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_ENUM:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return enumerated_type_;
    }

    inline CompleteEnumeratedType& enumerated_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_ENUM:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return enumerated_type_;
    }

    inline void bitmask_type(CompleteBitmaskType _bitmask_type)
    {
        bitmask_type_ = _bitmask_type;
        d_ = TK_BITMASK;
    }
    inline const CompleteBitmaskType& bitmask_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_BITMASK:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return bitmask_type_;
    }

    inline CompleteBitmaskType& bitmask_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_BITMASK:
            b = true;
            break;
            default:
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return bitmask_type_;
    }

    inline void extended_type(CompleteExtendedType _extended_type)
    {
        extended_type_ = _extended_type;
        d_ = TK_NONE;
    }

    inline const CompleteExtendedType& extended_type() const
    {
        bool b = false;
        switch(d_)
        {
            case TK_ALIAS:
            case TK_ANNOTATION:
            case TK_STRUCTURE:
            case TK_UNION:
            case TK_BITSET:
            case TK_SEQUENCE:
            case TK_ARRAY:
            case TK_MAP:
            case TK_ENUM:
            case TK_BITMASK:
            break;
            default:
            b = true;
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return extended_type_;
    }

    inline CompleteExtendedType& extended_type()
    {
        bool b = false;
        switch(d_)
        {
            case TK_ALIAS:
            case TK_ANNOTATION:
            case TK_STRUCTURE:
            case TK_UNION:
            case TK_BITSET:
            case TK_SEQUENCE:
            case TK_ARRAY:
            case TK_MAP:
            case TK_ENUM:
            case TK_BITMASK:
            break;
            default:
            b = true;
            break;
        }
        if (!b)
        {
            std::cerr << "This member hasn't been selected." << std::endl;
        }
        return extended_type_;
    }

    bool operator==(const CompleteTypeObject& other) const;

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
    octet d_;

    CompleteAliasType alias_type_;
    CompleteAnnotationType annotation_type_;
    CompleteStructType struct_type_;
    CompleteUnionType union_type_;
    CompleteBitsetType bitset_type_;
    CompleteSequenceType sequence_type_;
    CompleteArrayType array_type_;
    CompleteMapType map_type_;
    CompleteEnumeratedType enumerated_type_;
    CompleteBitmaskType bitmask_type_;
    CompleteExtendedType extended_type_;
};

class MinimalTypeObject final
{
public:

    MinimalTypeObject() = default;
    ~MinimalTypeObject() = default;
    MinimalTypeObject(const MinimalTypeObject& x) = default;
    MinimalTypeObject(MinimalTypeObject&& x) = default;
    MinimalTypeObject& operator=(const MinimalTypeObject& x) = default;
    MinimalTypeObject& operator=(MinimalTypeObject&& x) = default;

    inline void set_d(octet __d) { d_ = __d; }
    inline octet get_d() const { return d_; }
    inline octet& get_d() { return d_; }

    inline void alias_type(MinimalAliasType _alias_type) {
        alias_type_ = _alias_type;
    }

    inline const MinimalAliasType& alias_type() const {
        return alias_type_;
    }
    inline MinimalAliasType& alias_type() {
        return alias_type_;
    }

    inline void annotation_type(MinimalAnnotationType _annotation_type) {
        annotation_type_ = _annotation_type;
    }

    inline const MinimalAnnotationType& annotation_type() const {
        return annotation_type_;
    }

    inline MinimalAnnotationType& annotation_type() {
        return annotation_type_;
    }

    inline void struct_type(MinimalStructType _struct_type) {
        struct_type_ = _struct_type;
    }

    inline const MinimalStructType& struct_type() const {
        return struct_type_;
    }

    inline MinimalStructType& struct_type() {
        return struct_type_;
    }

    inline void union_type(MinimalUnionType _union_type) {
        union_type_ = _union_type;
    }

    inline const MinimalUnionType& union_type() const {
        return union_type_;
    }

    inline MinimalUnionType& union_type() {
        return union_type_;
    }

    inline void bitset_type(MinimalBitsetType _bitset_type) {
        bitset_type_ = _bitset_type;
    }

    inline const MinimalBitsetType& bitset_type() const {
        return bitset_type_;
    }

    inline MinimalBitsetType& bitset_type() {
        return bitset_type_;
    }

    inline void sequence_type(MinimalSequenceType _sequence_type) {
        sequence_type_ = _sequence_type;
    }

    inline const MinimalSequenceType& sequence_type() const {
        return sequence_type_;
    }

    inline MinimalSequenceType& sequence_type() {
        return sequence_type_;
    }

    inline void array_type(MinimalArrayType _array_type) {
        array_type_ = _array_type;
    }

    inline const MinimalArrayType& array_type() const {
        return array_type_;
    }

    inline MinimalArrayType& array_type() {
        return array_type_;
    }

    inline void map_type(MinimalMapType _map_type) {
        map_type_ = _map_type;
    }

    inline const MinimalMapType& map_type() const {
        return map_type_;
    }

    inline MinimalMapType& map_type() {
        return map_type_;
    }

    inline void enumerated_type(MinimalEnumeratedType _enumerated_type) {
        enumerated_type_ = _enumerated_type;
    }

    inline const MinimalEnumeratedType& enumerated_type() const {
        return enumerated_type_;
    }

    inline MinimalEnumeratedType& enumerated_type() {
        return enumerated_type_;
    }

    inline void bitmask_type(MinimalBitmaskType _bitmask_type) {
        bitmask_type_ = _bitmask_type;
    }
    inline const MinimalBitmaskType& bitmask_type() const {
        return bitmask_type_;
    }
    inline MinimalBitmaskType& bitmask_type() {
        return bitmask_type_;
    }

    inline void extended_type(MinimalExtendedType _extended_type) {
        extended_type_ = _extended_type;
    }
    inline const MinimalExtendedType& extended_type() const {
        return extended_type_;
    }
    inline MinimalExtendedType& extended_type() {
        return extended_type_;
    }

    bool operator==(
        const CompleteTypeObject& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    octet d_;
    MinimalAliasType alias_type_;
    MinimalAnnotationType annotation_type_;
    MinimalStructType struct_type_;
    MinimalUnionType union_type_;
    MinimalBitsetType bitset_type_;
    MinimalSequenceType sequence_type_;
    MinimalArrayType array_type_;
    MinimalMapType map_type_;
    MinimalEnumeratedType enumerated_type_;
    MinimalBitmaskType bitmask_type_;
    MinimalExtendedType extended_type_;
};

class GS_DDS4CPP_API TypeObject
{
public:
    TypeObject();

    ~TypeObject();

    TypeObject(const TypeObject& x);

    TypeObject(TypeObject&& x);

    TypeObject& operator=(const TypeObject& x);

    TypeObject& operator=(TypeObject&& x);

    inline void set_d(uint8_t __d) {
        d_ = __d;
    }

    inline uint8_t get_d() const {
        return d_;
    }

    inline uint8_t& get_d() {
        return d_;
    }

    void set_complete(const CompleteTypeObject& _complete);

    void set_complete(CompleteTypeObject&& _complete);

    const CompleteTypeObject& get_complete() const;

    CompleteTypeObject& get_complete();

    void set_minimal(const MinimalTypeObject& _minimal);

    void set_minimal(MinimalTypeObject&& _minimal);

    const MinimalTypeObject& get_minimal() const;

    MinimalTypeObject& get_minimal();

    bool operator==(const TypeObject& other) const {
        return true;
    }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    uint8_t d_;
    CompleteTypeObject complete_;
    MinimalTypeObject minimal_;
};

typedef std::vector<TypeObject> TypeObjectSeq;

typedef TypeObjectSeq StronglyConnectedComponent;

class TypeIdentifierTypeObjectPair final
{
public:

    TypeIdentifierTypeObjectPair() = default;

    ~TypeIdentifierTypeObjectPair() = default;

    TypeIdentifierTypeObjectPair(const TypeIdentifierTypeObjectPair& x) = default;

    TypeIdentifierTypeObjectPair(TypeIdentifierTypeObjectPair&& x) = default;

    TypeIdentifierTypeObjectPair& operator=(const TypeIdentifierTypeObjectPair& x) = default;

    TypeIdentifierTypeObjectPair& operator=(TypeIdentifierTypeObjectPair&& x) = default;

    inline void set_type_identifier(
        const TypeIdentifier& _type_identifier) {
        type_identifier_ = _type_identifier;
    }

    inline void set_type_identifier(
        TypeIdentifier&& _type_identifier) {
        type_identifier_ = std::move(_type_identifier);
    }

    inline const TypeIdentifier& get_type_identifier() const { return type_identifier_; }

    inline TypeIdentifier& get_type_identifier() { return type_identifier_; }

    inline void set_type_object(
        const TypeObject& _type_object) {
        type_object_ = _type_object;
    }

    inline void set_type_object(
        TypeObject&& _type_object) {
        type_object_ = std::move(_type_object);
    }

    inline const TypeObject& get_type_object() const { return type_object_; }

    inline TypeObject& get_type_object() { return type_object_; }


    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:
    TypeIdentifier type_identifier_;
    TypeObject type_object_;
};

typedef std::vector<TypeIdentifierTypeObjectPair> TypeIdentifierTypeObjectPairSeq;

class TypeIdentifierPair final
{
public:
    TypeIdentifierPair() = default;

    ~TypeIdentifierPair() = default;

    TypeIdentifierPair(const TypeIdentifierPair& x) = default;

    TypeIdentifierPair(TypeIdentifierPair&& x) = default;

    TypeIdentifierPair& operator=(const TypeIdentifierPair& x) = default;

    TypeIdentifierPair& operator=(TypeIdentifierPair&& x) = default;

    inline void set_type_identifier1(
        const TypeIdentifier& _type_identifier1) {
        type_identifier1_ = _type_identifier1;
    }

    inline void set_type_identifier1(
        TypeIdentifier&& _type_identifier1) {
        type_identifier1_ = std::move(_type_identifier1);
    }

    inline const TypeIdentifier& get_type_identifier1() const { return type_identifier1_; }

    inline TypeIdentifier& get_type_identifier1() { return type_identifier1_; }

    inline void set_type_identifier2(
        const TypeIdentifier& _type_identifier2) {
        type_identifier2_ = _type_identifier2;
    }

    inline void set_type_identifier2(
        TypeIdentifier&& _type_identifier2) {
        type_identifier2_ = std::move(_type_identifier2);
    }

    inline const TypeIdentifier& get_type_identifier2() const { return type_identifier2_; }

    inline TypeIdentifier& get_type_identifier2() { return type_identifier2_; }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);
    
private:

    TypeIdentifier type_identifier1_;
    TypeIdentifier type_identifier2_;
};

typedef std::vector<TypeIdentifierPair> TypeIdentifierPairSeq;

class TypeIdentifierWithSize
{
public:

    TypeIdentifierWithSize() = default;

    ~TypeIdentifierWithSize() = default;

    TypeIdentifierWithSize(const TypeIdentifierWithSize& x) = default;

    TypeIdentifierWithSize(TypeIdentifierWithSize&& x) = default;

    TypeIdentifierWithSize& operator=(const TypeIdentifierWithSize& x) = default;

    TypeIdentifierWithSize& operator=(TypeIdentifierWithSize&& x) = default;

    inline void set_type_id(
        const TypeIdentifier& _type_id) {
        type_id_ = _type_id;
    }
    inline void set_type_id(
        TypeIdentifier&& _type_id) {
        type_id_ = std::move(_type_id);
    }
    inline const TypeIdentifier& get_type_id() const { return type_id_; }
    inline TypeIdentifier& get_type_id() { return type_id_; }

    inline void set_typeobject_serialized_size(
        const uint32_t& _typeobject_serialized_size) {
        typeobject_serialized_size_ = _typeobject_serialized_size;
    }
    inline void set_typeobject_serialized_size(
        uint32_t&& _typeobject_serialized_size) {
        typeobject_serialized_size_ = std::move(_typeobject_serialized_size);
    }
    inline const uint32_t& get_typeobject_serialized_size() const { return typeobject_serialized_size_; }
    inline uint32_t& get_typeobject_serialized_size() { return typeobject_serialized_size_; }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeIdentifier type_id_;
    uint32_t typeobject_serialized_size_;
};

typedef std::vector<TypeIdentifierWithSize> TypeIdentifierWithSizeSeq;

class TypeIdentifierWithDependencies
{
public:

    TypeIdentifierWithDependencies() = default;

    ~TypeIdentifierWithDependencies() = default;

    TypeIdentifierWithDependencies(const TypeIdentifierWithDependencies& x) = default;

    TypeIdentifierWithDependencies(TypeIdentifierWithDependencies&& x) = default;

    TypeIdentifierWithDependencies& operator=(const TypeIdentifierWithDependencies& x) = default;

    TypeIdentifierWithDependencies& operator=(TypeIdentifierWithDependencies&& x) = default;

    inline void set_typeid_with_size(
        const TypeIdentifierWithSize& _typeid_with_size) {
        typeid_with_size_ = _typeid_with_size;
    }

    inline void set_typeid_with_size(
        TypeIdentifierWithSize&& _typeid_with_size) {
        typeid_with_size_ = std::move(_typeid_with_size);
    }

    inline const TypeIdentifierWithSize& get_typeid_with_size() const { return typeid_with_size_; }

    inline TypeIdentifierWithSize& get_typeid_with_size() { return typeid_with_size_; }

    inline void set_dependent_typeid_count(
        const int32_t& _dependent_typeid_count) {
        dependent_typeid_count_ = _dependent_typeid_count;
    }

    inline void set_dependent_typeid_count(
        int32_t&& _dependent_typeid_count) {
        dependent_typeid_count_ = std::move(_dependent_typeid_count);
    }

    inline const int32_t& get_dependent_typeid_count() const { return dependent_typeid_count_; }

    inline int32_t& get_dependent_typeid_count() { return dependent_typeid_count_; }

    inline void set_dependent_typeids(
        const TypeIdentifierWithSizeSeq& _dependent_typeids) {
        dependent_typeids_ = _dependent_typeids;
    }
    inline void set_dependent_typeids(
        TypeIdentifierWithSizeSeq&& _dependent_typeids) {
        dependent_typeids_ = std::move(_dependent_typeids);
    }

    inline const TypeIdentifierWithSizeSeq& get_dependent_typeids() const { return dependent_typeids_; }

    inline TypeIdentifierWithSizeSeq& get_dependent_typeids() { return dependent_typeids_; }

    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeIdentifierWithSize typeid_with_size_;
    int32_t dependent_typeid_count_;
    TypeIdentifierWithSizeSeq dependent_typeids_;
};

typedef std::vector<TypeIdentifierWithDependencies> TypeIdentifierWithDependenciesSeq;

class TypeInformation
{
public:

    TypeInformation() = default;

    ~TypeInformation() = default;

    TypeInformation(const TypeInformation& x) = default;

    TypeInformation(TypeInformation&& x) = default;

    TypeInformation& operator=(const TypeInformation& x) = default;

    TypeInformation& operator=(TypeInformation&& x) = default;

    inline void set_minimal(
        const TypeIdentifierWithDependencies& _minimal) {
        minimal_ = _minimal;
    }

    inline void set_minimal(
        TypeIdentifierWithDependencies&& _minimal) {
        minimal_ = std::move(_minimal);
    }

    inline const TypeIdentifierWithDependencies& get_minimal() const { return minimal_; }

    inline TypeIdentifierWithDependencies& get_minimal() { return minimal_; }

    inline void set_complete(
        const TypeIdentifierWithDependencies& _complete) {
        complete_ = _complete;
    }

    inline void set_complete(
        TypeIdentifierWithDependencies&& _complete) {
        complete_ = std::move(_complete);
    }

    inline const TypeIdentifierWithDependencies& get_complete() const { return complete_; }

    inline TypeIdentifierWithDependencies& get_complete() { return complete_; }
    
    DdsCdr& serialize(DdsCdr& cdr) const;

    DdsCdr& deserialize(DdsCdr& cdr);

private:

    TypeIdentifierWithDependencies minimal_;
    TypeIdentifierWithDependencies complete_;
};

typedef std::vector<TypeInformation> TypeInformationSeq;

}
}

#endif 
