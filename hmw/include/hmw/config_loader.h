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

#ifndef _HMW_CONFIG_LOADER_H_
#define _HMW_CONFIG_LOADER_H_

#include "hmw/ret_type.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HMW_CONFIG_FILE_PATH_ENV "DAL_CONFIG_PATH"

hmw_ret_t hmw_load_config_from_path(const char* path, void* config);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_CONFIG_LOADER_H_