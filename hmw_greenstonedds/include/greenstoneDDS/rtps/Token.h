/**
*Author: zbf
*Date: 2021/01/23
*Desc:
*/
#ifndef __GSTONE_TOKEN_H
#define __GSTONE_TOKEN_H

#include "Security_types.h"
#include "Service_types.h"


class DdsCdr;

namespace gstone
{
	namespace security
	{

		//@security-7.2.3,DataHolder uesed to hold generic data.
		///it appears as a building block for other types,such as Token and GenericMessageData.
		///it maybe used for information exchange over the Network,so it shall be serialized using Extended SecureCdr_t format.
		class GS_DDS4CPP_API DataHolder
		{
		public:
			//init interfaces.
			DataHolder(const gstring_t& _classId = ""): class_id_(_classId)
			{
			}

			DataHolder(const DataHolder& _other)
				: class_id_(_other.class_id_)
				, properties_(_other.properties_)
				, binary_properties_(_other.binary_properties_)
			{}

			gvoid_t class_id(const gstring_t& _class_id)
			{
				this->class_id_ = _class_id;
			}

			DataHolder& operator=(const DataHolder& _other)
			{
				if (&_other == this)
				{
					return *this;
				}

				this->class_id_ = _other.class_id_;
				this->properties_ = _other.properties_;
				this->binary_properties_ = _other.binary_properties_;
				return *this;
			}

			//7.2.4.3,TokenNil
			gbool_t is_nil() const
			{
				return ((this->class_id_.empty()) && (this->properties_.empty()) && (this->binary_properties_.empty()));
			}

		public:
			//@extends
			virtual DdsCdr& serialize(DdsCdr& _cdr) const;
			virtual DdsCdr& deserialize(DdsCdr& _cdr);

		public:
			//attributes
			gstring_t class_id_;
			PropertySeq properties_;
			BinaryPropertySeq binary_properties_;

		public:
			virtual ~DataHolder() {}
		};


		//security-7.2.4
		///The Token class is structurally identical to the DataHolder class and therefore has the SAME structure for tall plugin implementations.
		///However,the contents and interpretation of the Token objects shall be specified by each plugin implementation.

		typedef std::vector<DataHolder> DataHolderSeq;
		typedef DataHolder Token;
		typedef Token MessageToken;
		//@security-9.3.2.4,which contains future_challenge
		typedef MessageToken AuthRequestMessageToken;
		typedef MessageToken HandshakeMessageToken;
		//@security-9.3.2.1,IdentityToken for builtin Authentication plugin,
		//which contains dds.cert.sn,dds.cert.algo,dds.ca.sn.dds.ca.algo
		typedef Token IdentityToken;
		//@security-9.3.2.2,which contains ocsp_status
		typedef Token IdentityStatusToken;
		//@security-9.3.2.3,which contains dds.perm_ca.sn,dds.perm_ca.algo
		typedef Token PermissionsToken;
		//@security-9.3.2.3,which contains c.id,c.perm
		typedef Token AuthenticatedPeerCredentialToken;
		typedef Token PermissionsCredentialToken;

		typedef IdentityToken* IdentityToken_ptr;
		typedef IdentityStatusToken* IdentityStatusToken_ptr;
		typedef PermissionsToken* PermissionsToken_ptr;
		typedef PermissionsCredentialToken* PermissionsCredentialToken_ptr;
		typedef HandshakeMessageToken* HandshakeMessageToken_ptr;
		typedef AuthenticatedPeerCredentialToken* AuthenticatedPeerCredentialToken_ptr;

		typedef Token CryptoToken;
		typedef Token ParticipantCryptoToken;
		typedef Token DatawriterCryptoToken;
		typedef Token DatareaderCryptoToken;
		typedef std::vector<HandshakeMessageToken> HandshakeMessageTokenSeq;
		typedef std::vector<CryptoToken> CryptoTokenSeq;
		typedef CryptoTokenSeq ParticipantCryptoTokenSeq;
		typedef CryptoTokenSeq DatawriterCryptoTokenSeq;
		typedef CryptoTokenSeq DatareaderCryptoTokenSeq;

	}
}

//define the token
typedef gstone::security::IdentityToken IdentityToken;
typedef gstone::security::PermissionsToken PermissionsToken;

#endif /*__GSTONE_TOKEN_H*/
