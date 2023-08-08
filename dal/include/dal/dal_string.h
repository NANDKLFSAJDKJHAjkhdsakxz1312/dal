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

#ifndef _DAL_STRING_H_
#define _DAL_STRING_H_
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_STRING                                                                             \
    {                                                                                              \
        0, 0                                                                                       \
    }

// after using this structure, you must call RESET_STRING explicitly,
// otherwise it will cause a memory leak.
typedef struct dal_string_s
{
    char* str;
    uint64_t length;
} dal_string_t;

#define RESET_STRING(obj)                                                                          \
    {                                                                                              \
        free((obj)->str);                                                                          \
        (obj)->length = 0;                                                                         \
    }

#define SET_STRING(obj, c_str, len)                                                                \
    {                                                                                              \
        const char* tmp_c_str = (c_str);                                                           \
        if ((obj)->str != NULL) {                                                                  \
            RESET_STRING(obj);                                                                     \
        }                                                                                          \
        (obj)->str = (char*)malloc((len) + 1);                                                     \
        memcpy((obj)->str, (tmp_c_str), (len));                                                    \
        (obj)->length = (len);                                                                     \
    }

#ifdef __cplusplus
}
#endif

#endif  // _DAL_STRING_H_