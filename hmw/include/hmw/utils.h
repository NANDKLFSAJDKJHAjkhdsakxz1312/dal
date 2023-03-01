/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_UTILS_H_
#define _HMW_UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hmw_utils_allocator_s
{
    void* (*allocate)(size_t size);
    void (*deallocate)(void* pointer);
    void* (*reallocate)(void* pointer, size_t size);
    void* (*zero_allocate)(size_t number_of_elements, size_t size_of_element);
} hmw_utils_allocator_t;

hmw_utils_allocator_t hmw_utils_get_allocator(void);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_UTILS_H_
