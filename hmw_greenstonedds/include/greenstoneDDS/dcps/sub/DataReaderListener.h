/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAREADERLISTENER_API_H
#define __GSTONE_DATAREADERLISTENER_API_H

#include "../core/Status.h"
#include "../core/Listener.h"
#include "rtps/basetypes/Guid.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace sub
{

    class DataReader;
    class GS_DDS4CPP_API DataReaderListener: virtual public dds::core::Listener
    {
        public:
            typedef dds::sub::DataReader *DataReader_out;
        public:
            DataReaderListener();
            ~DataReaderListener();
        public:

            virtual void on_requested_deadline_missed(DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus &status);
            virtual void on_requested_incompatible_qos(DataReader_out reader, dds::core::status::RequestedIncompatibleQosStatus &status);
            virtual void on_sample_rejected(DataReader_out reader, dds::core::status::SampleRejectedStatus &status);
            virtual void on_liveliness_changed(DataReader_out reader, dds::core::status::LivelinessChangedStatus &status);
            virtual void on_data_available(DataReader_out reader);
            virtual void on_subscription_matched(DataReader_out reader, dds::core::status::SubscriptionMatchedStatus &status);
            virtual void on_sample_lost(DataReader_out reader, dds::core::status::SampleLostStatus &status);
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAREADERLISTENER_API_H*/
