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

#include "dal/identifier.h"

#ifdef __cplusplus
extern "C" {
#endif

const char* dal_dds_impls[3] = {
    DAL_FASTDDS_IDENTIFIER,
    DAL_CYCLONEDDS_IDENTIFIER,
    DAL_RTICONNEXTDDS_IDENTIFIER
};

#ifdef __cplusplus
}
#endif