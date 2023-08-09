/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _DAL_CYCLONEDDS_STATUSMASK_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_STATUSMASK_CONVERTER_HPP_

#include "dds/dds.h"
#include "dal/ret_type.h"
#include "dal/status.h"

#define CYCLONE_DOMAIN_PARTICIPANT_STATUS_MASK (0u)
#define CYCLONE_PUBLISHER_STATUS_MASK (0u)
#define CYCLONE_SUBSCRIBER_STATUS_MASK (DDS_DATA_ON_READERS_STATUS)
#define CYCLONE_TOPIC_STATUS_MASK (DDS_INCONSISTENT_TOPIC_STATUS)

#define CYCLONE_WRITER_STATUS_MASK (DDS_LIVELINESS_LOST_STATUS          |\
                                    DDS_OFFERED_DEADLINE_MISSED_STATUS  |\
                                    DDS_OFFERED_INCOMPATIBLE_QOS_STATUS |\
                                    DDS_PUBLICATION_MATCHED_STATUS)

#define CYCLONE_READER_STATUS_MASK (DDS_SAMPLE_REJECTED_STATUS              |\
                                    DDS_LIVELINESS_CHANGED_STATUS           |\
                                    DDS_REQUESTED_DEADLINE_MISSED_STATUS    |\
                                    DDS_REQUESTED_INCOMPATIBLE_QOS_STATUS   |\
                                    DDS_DATA_AVAILABLE_STATUS               |\
                                    DDS_SAMPLE_LOST_STATUS                  |\
                                    DDS_SUBSCRIPTION_MATCHED_STATUS)

class StatusMaskConverter
{
protected:
    StatusMaskConverter();
    static StatusMaskConverter* singleton_;

public:
    StatusMaskConverter(StatusMaskConverter& other) = delete;
    void operator=(const StatusMaskConverter&) = delete;
    static StatusMaskConverter* GetInstance();

    void ConvertStatusMaskFromDalToCyclonedds(dal_status_mask_t d_mask, uint32_t* c_mask);
    void FilterDomainParticipantStatusMask(uint32_t* c_mask);
    void FilterPublisherStatusMask(uint32_t* c_mask);
    void FilterSubscriberStatusMask(uint32_t* c_mask);
    void FilterTopicStatusMask(uint32_t* c_mask);
    void FilterDataWriterStatusMask(uint32_t* c_mask);
    void FilterDataReaderStatusMask(uint32_t* c_mask);
};

#endif  // _DAL_CYCLONEDDS_STATUSMASK_CONVERTER_HPP_