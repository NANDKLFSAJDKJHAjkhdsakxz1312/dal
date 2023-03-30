/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_QOSPOLICYCOUNT_H
#define __GSTONE_QOSPOLICYCOUNT_H

#include <vector>
#include "../dds_base_type.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace core
{
namespace policy
{
    class QosPolicyCount;
    typedef std::vector<QosPolicyCount> QosPolicyCountSeq;

    class GS_DDS4CPP_API QosPolicyCount
    {
        public:
            QosPolicyCount(DDS::QosPolicyId_t policyId,DDS::GSTONE_INT32 count):_policyId(policyId),_count(count){}
            QosPolicyCount(const QosPolicyCount &other):_policyId(other.policy_id()),_count(other.count()){}
            DDS::QosPolicyId_t policy_id()const{return this->_policyId;}
            DDS::GSTONE_INT32 count()const{return this->_count;}
			void count(DDS::GSTONE_INT32 _count)
			{
				this->_count = _count;
			}

            bool operator ==(const QosPolicyCount &other) const{
                return _policyId==other.policy_id()&&_count==other.count();
            }
        protected:
            DDS::QosPolicyId_t _policyId;
            DDS::GSTONE_INT32 _count;
    };
}
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_QOSPOLICYCOUNT_H*/
