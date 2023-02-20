/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/sequence_base.h"
#ifdef __cplusplus
extern "C"
{
#endif

struct SEQUENCE_BASE * new_sequence_base(
    const char* type_name, uint64_t type_size, uint64_t capacity){
    struct SEQUENCE_BASE * sequence = (struct SEQUENCE_BASE *)malloc(sizeof(struct SEQUENCE_BASE));

    sequence->_size = 0;
    sequence->_capacity = capacity;
    
    sequence->_type_name = type_name;
    sequence->_element_size = type_size;

    sequence->_handle = (uint8_t*) malloc(capacity*type_size);
    memset(sequence->_handle, 0, capacity*type_size);
    return sequence;
}

#ifdef __cplusplus
}
#endif
