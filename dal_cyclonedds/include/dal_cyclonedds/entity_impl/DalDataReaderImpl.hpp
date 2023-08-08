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

#ifndef _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_
#define _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_

#include "dds/dds.h"
#include "dal_cyclonedds/utils/ReferenceCount.hpp"
#include "dal_cyclonedds/listener_impl/DataReaderListenerImpl.hpp"

class DalDataReaderImpl
{
public:
    explicit DalDataReaderImpl(dds_entity_t cyclone_datareader, DataReaderListenerImpl* listener);
    ~DalDataReaderImpl();

    dds_entity_t CycloneddsDataReader();
    dds_entity_t CycloneddsDataReaderCondition();
private:
    DataReaderListenerImpl* listener_ = nullptr;
    dds_entity_t cyclone_datareader_ = -1;
};

#endif  // _DAL_CYCLONEDDS_DAL_DATAREADER_IMPL_HPP_
