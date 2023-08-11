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

#ifndef _DAL_IDENTIFIER_H_
#define _DAL_IDENTIFIER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_FASTDDS_IDENTIFIER "FASTDDS"
#define DAL_GREENSTONEDDS_IDENTIFIER "GREENSTONEDDS"
#define DAL_CYCLONEDDS_IDENTIFIER "CYCLONEDDS"
#define DAL_RTICONNEXTDDS_IDENTIFIER "RTICONNEXTDDS"

const char* dal_get_identifier();

extern const char* dal_dds_impls[3];

#ifdef __cplusplus
}
#endif

#endif  // _DAL_IDENTIFIER_H_