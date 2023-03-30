/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAWRITERLISTENER_API_H
#define __GSTONE_DATAWRITERLISTENER_API_H

#include "../core/Listener.h"
#include "../core/Status.h"
#include "DataWriter.h"
#include "rtps/basetypes/Guid.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{
    class DataWriter;
    class GS_DDS4CPP_API DataWriterListener: public virtual dds::core::Listener
    {
        public:
           typedef dds::pub::DataWriter *DataWriter_out;
        public:
            DataWriterListener();
            ~DataWriterListener();
        public:
        
            virtual void on_offered_deadline_missed(
                DataWriter_out dataWriter,
                const dds::core::status::OfferedDeadlineMissedStatus& status);

            virtual void on_liveliness_lost(
                DataWriter_out dataWriter, 
                dds::core::status::LivelinessLostStatus &status);

            virtual void on_offered_incompatible_qos(
                DataWriter_out writer,
                const dds::core::status::OfferedIncompatibleQosStatus&  status);

            virtual void on_publication_matched(
                DataWriter_out writer,
                const dds::core::status::PublicationMatchedStatus& status);

    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAWRITERLISTENER_API_H*/
