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

#ifndef _HMW_RTI_PARTICIPANT_MONITOR_HPP_
#define _HMW_RTI_PARTICIPANT_MONITOR_HPP_

#include <iostream>
#include "ndds/ndds_cpp.h"
#include "hmw/ret_type.h"
#include "hmw/guid.h"
#include "hmw/domain_participant.h"
#include "hmw/participant_monitor.h"
#include "hmw_rticonnextdds/converter/GuidConverter.hpp"

class ParticipantBuiltinTopicDataListener :
		public DDSDataReaderListener {
	public:
	virtual void on_data_available(DDSDataReader *reader) override;
};

#endif  // _HMW_RTI_PARTICIPANT_MONITOR_HPP_