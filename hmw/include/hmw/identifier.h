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

#ifndef _HMW_IDENTIFIER_H_
#define _HMW_IDENTIFIER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define HMW_FASTDDS_IDENTIFIER "hmw_fastdds"
#define HMW_GREENSTONE_IDENTIFIER "hmw_greenstonedds"
#define HMW_CYCLONE_IDENTIFIER "hmw_cyclonedds"
#define HMW_CONNEXT_IDENTIFIER "hmw_connextdds"

const char* hmw_get_identifier();

#ifdef __cplusplus
}
#endif

#endif  // _HMW_IDENTIFIER_H_