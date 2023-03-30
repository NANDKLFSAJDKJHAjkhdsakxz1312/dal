/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_STATUS_API_H
#define __GSTONE_STATUS_API_H

#include "dds_base_type.h"
#include "../qos/QosPolicyCount.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace core
{
namespace status
{
    class GS_DDS4CPP_API BaseStatus
    {
        public:
            BaseStatus():_total_count(0), _total_count_change(0) { }
            
            DDS::GSTONE_INT32 total_count() const
            {
                return _total_count;
            }

            DDS::GSTONE_INT32 total_count_change() const
            {
                return _total_count_change;
            }

            void total_count(DDS::GSTONE_INT32 total_count)
            {
                _total_count = total_count;
            }

            void total_count_change(DDS::GSTONE_INT32 total_count_change)
            {
                _total_count_change = total_count_change;
            }

        protected:
            DDS::GSTONE_INT32 _total_count;
            DDS::GSTONE_INT32 _total_count_change;
    };

    class GS_DDS4CPP_API SampleLostStatus: public BaseStatus
    {
        public:
            SampleLostStatus(){}
        public:
            bool operator ==(const SampleLostStatus& other) const
            {
                return other.total_count() == _total_count;
            }

    };


    class GS_DDS4CPP_API InconsistentTopicStatus: public BaseStatus
    {
    public:
        InconsistentTopicStatus(){ };

    public:
        bool operator ==(const InconsistentTopicStatus& other) const
        {
            return other.total_count() == _total_count ;
        }
    };


    class GS_DDS4CPP_API SampleRejectedStatus: public BaseStatus
    {
        public:
            SampleRejectedStatus():
            _last_reason(DDS::SampleRejectedStatusKind::NOT_REJECTED),
            _last_instance_handle(0) { };

        public:

            DDS::SampleRejectedStatusKind last_reason() const
            {
                return _last_reason;
            }

            const DDS::InstanceHandle_t last_instance_handle() const
            {
                return _last_instance_handle;
            }

            void last_reason(DDS::SampleRejectedStatusKind last_reason)
            {
                _last_reason = last_reason;
            }

            void last_instance_handle(DDS::InstanceHandle_t last_instance_handle)
            {
                _last_instance_handle = last_instance_handle;
            }

            bool operator ==(const SampleRejectedStatus& other) const
            {
                return other.total_count() == _total_count &&
                    other.last_reason() == _last_reason &&
                    other.last_instance_handle() == _last_instance_handle;
            }

        protected:
            DDS::SampleRejectedStatusKind _last_reason;
            DDS::InstanceHandle_t _last_instance_handle;
    };

    class GS_DDS4CPP_API PublicationMatchedStatus: public BaseStatus
    {
        public:
            PublicationMatchedStatus() :
                _current_count(0), 
                _current_count_change(0), 
                _last_subscription_handle(0) { }

        public:

            DDS::GSTONE_INT32 current_count() const
            {
                return _current_count;
            }

            DDS::GSTONE_INT32 current_count_change() const
            {
                return _current_count_change;
            }

            const DDS::InstanceHandle_t last_subscription_handle() const
            {
                return _last_subscription_handle;
            }

            void current_count(DDS::GSTONE_INT32 current_count)
            {
                _current_count = current_count;
            }

            void current_count_change(DDS::GSTONE_INT32 current_count_change)
            {
                _current_count_change = current_count_change;
            }

            void last_subscription_handle(DDS::InstanceHandle_t last_subscription_handle)
            {
                _last_subscription_handle = last_subscription_handle;
            }

            bool operator ==(const PublicationMatchedStatus& other) const
            {
                return other.total_count() == _total_count &&
                    other.current_count() == _current_count &&
                    other.last_subscription_handle() == _last_subscription_handle;
            }

        protected:
            DDS::GSTONE_INT32 _current_count;
            DDS::GSTONE_INT32 _current_count_change;
            DDS::InstanceHandle_t _last_subscription_handle;
    };

    class GS_DDS4CPP_API LivelinessChangedStatus
    {
        public:
            LivelinessChangedStatus(){ }

        public:
            bool operator ==(const LivelinessChangedStatus& other) const
            {
                return other.alive_count() == _alive_count && other.not_alive_count()==_not_alive_count;
            }
            DDS::GSTONE_INT32 alive_count()const{return _alive_count;}
            DDS::GSTONE_INT32 not_alive_count()const{return _not_alive_count;}
            DDS::GSTONE_INT32 alive_count_change()const{return _alive_count_change;}
            DDS::GSTONE_INT32 not_alive_count_change()const{return _not_alive_count_change;}
            DDS::InstanceHandle_t last_publication_handle(){return _last_publication_handle;}

            void alive_count(DDS::GSTONE_INT32 alive_count){_alive_count=alive_count;}
            void not_alive_count(DDS::GSTONE_INT32 not_alive_count){_not_alive_count=not_alive_count;}
            void alive_count_change(DDS::GSTONE_INT32 alive_count_change){_alive_count_change=alive_count_change;}
            void not_alive_count_change(DDS::GSTONE_INT32 not_alive_count_change){_not_alive_count_change=not_alive_count_change;}
            void last_publication_handle(DDS::InstanceHandle_t handle){_last_publication_handle=handle;}
        protected:
            DDS::GSTONE_INT32 _alive_count;
            DDS::GSTONE_INT32 _not_alive_count;
            DDS::GSTONE_INT32 _alive_count_change;
            DDS::GSTONE_INT32 _not_alive_count_change;
            DDS::InstanceHandle_t _last_publication_handle; 

    };


    class GS_DDS4CPP_API OfferedDeadlineMissedStatus: public BaseStatus
    {
        public:
            OfferedDeadlineMissedStatus() :_last_instance_handle(0) { }

        public:
            const DDS::InstanceHandle_t last_instance_handle() const
            {
                return _last_instance_handle;
            }

            void last_instance_handle(DDS::InstanceHandle_t last_instance_handle)
            {
                _last_instance_handle = last_instance_handle;
            }

            bool operator ==(const OfferedDeadlineMissedStatus& other) const
            {
                return other.total_count() == _total_count &&
                    other.last_instance_handle() == _last_instance_handle;
            }

        protected:
            DDS::InstanceHandle_t _last_instance_handle;
    };

    class GS_DDS4CPP_API RequestedDeadlineMissedStatus: public BaseStatus
    {
    public:
        RequestedDeadlineMissedStatus() :_last_instance_handle(0) { }

    public:

        const DDS::InstanceHandle_t last_instance_handle() const
        {
            return _last_instance_handle;
        }

        void last_instance_handle(DDS::InstanceHandle_t last_instance_handle)
        {
            _last_instance_handle = last_instance_handle;
        }

        bool operator ==(const RequestedDeadlineMissedStatus& other) const
        {
            return other.total_count() == _total_count &&
                other.last_instance_handle() == _last_instance_handle;
        }

    protected:

        DDS::InstanceHandle_t _last_instance_handle;
    };



    class GS_DDS4CPP_API SubscriptionMatchedStatus: public BaseStatus
    {
    public:
        SubscriptionMatchedStatus() :
            _current_count(0), 
            _current_count_change(0), 
            _last_publication_handle(0) { }

    public:
        DDS::GSTONE_INT32 current_count() const
        {
            return _current_count;
        }

        DDS::GSTONE_INT32 current_count_change() const
        {
            return _current_count_change;
        }

        const DDS::InstanceHandle_t last_publication_handle() const
        {
            return _last_publication_handle;
        }

        void current_count(DDS::GSTONE_INT32 current_count)
        {
            _current_count = current_count;
        }

        void current_count_change(DDS::GSTONE_INT32 current_count_change)
        {
            _current_count_change = current_count_change;
        }

        void last_publication_handle(DDS::InstanceHandle_t last_publication_handle)
        {
            _last_publication_handle = last_publication_handle;
        }

        bool operator ==(const SubscriptionMatchedStatus& other) const
        {
            return other.total_count() == _total_count &&
                other.current_count() == _current_count &&
                other.last_publication_handle() == _last_publication_handle;
        }

    protected:
        DDS::GSTONE_INT32 _current_count;
        DDS::GSTONE_INT32 _current_count_change;
        DDS::InstanceHandle_t _last_publication_handle;

    };


    class GS_DDS4CPP_API LivelinessLostStatus: public BaseStatus
    {
    public:
        LivelinessLostStatus(){ }

    public:
        bool operator ==(const LivelinessLostStatus& other) const
        {
            return other.total_count() == _total_count;
        }
    };

    class GS_DDS4CPP_API RequestedIncompatibleQosStatus: public BaseStatus
    {
        public:
            RequestedIncompatibleQosStatus() :_last_policy_id(0) { }

        public  :
            DDS::QosPolicyId_t  last_policy_id() const
            {
                return _last_policy_id;
            }

            const dds::core::policy::QosPolicyCountSeq policies() const
            {
                return _policies;
            }

            const dds::core::policy::QosPolicyCountSeq& policies(dds::core::policy::QosPolicyCountSeq& dst) const
            {
                dst = _policies;
                return dst;
            }

            void last_policy_id(DDS::QosPolicyId_t last_policy_id)
            {
                _last_policy_id = last_policy_id;
            }

            void set_policies(dds::core::policy::QosPolicyCountSeq policies)
            {
                _policies = policies;
            }

            bool operator ==(const RequestedIncompatibleQosStatus& other) const
            {
                return other.total_count() == _total_count &&
                    other.last_policy_id() == _last_policy_id &&
                    other.policies() == _policies;
            }

        protected:
            DDS::QosPolicyId_t _last_policy_id;
            dds::core::policy::QosPolicyCountSeq _policies;

    };


    class GS_DDS4CPP_API OfferedIncompatibleQosStatus: public BaseStatus
    {
    public:
        OfferedIncompatibleQosStatus() : _last_policy_id(0) { }

    public  :
        DDS::QosPolicyId_t last_policy_id() const
        {
            return _last_policy_id;
        }

        const dds::core::policy::QosPolicyCountSeq policies() const
        {
            return _policies;
        }

        const dds::core::policy::QosPolicyCountSeq& policies(dds::core::policy::QosPolicyCountSeq& dst) const
        {
            dst = _policies;
            return dst;
        }

        void last_policy_id(DDS::QosPolicyId_t last_policy_id)
        {
            _last_policy_id = last_policy_id;
        }

        void set_policies(dds::core::policy::QosPolicyCountSeq policies)
        {
            _policies = policies;
        }

        bool operator ==(const OfferedIncompatibleQosStatus& other) const
        {
            return other.total_count() == _total_count &&
                other.last_policy_id() == _last_policy_id &&
                other.policies() == _policies;
        }

    protected:
        DDS::QosPolicyId_t _last_policy_id;
        dds::core::policy::QosPolicyCountSeq _policies;
    };

    class GS_DDS4CPP_API LostPacketStatisticInfo
    {
    public:
		int m_rejected_ownership = 0;
		int m_rejected_timeBasedFilter = 0;
		int m_rejected_lifespan = 0;
		int m_rejected_history = 0;
		int m_rejected_resourceLimits = 0;
		int m_rejected_dataRepeat = 0;
		int m_rejected_sequenceNumber = 0;
		int m_lost_sample = 0;
    };
}
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_STATUS_API_H*/
