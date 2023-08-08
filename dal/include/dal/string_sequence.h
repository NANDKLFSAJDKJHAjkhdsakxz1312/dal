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

#ifndef _DAL_STRING_SEQUENCE_H_
#define _DAL_STRING_SEQUENCE_H_
#include <stdint.h>
#include <stddef.h>

#include "dal_string.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_STR_SEQ_CAPACITY 0xff
#define DEFAULT_STR_SEQ                                                                            \
    {                                                                                              \
        0, 0, 0                                                                                    \
    }

// after using this structure, you must call 'string_seq_reset' explicitly,
// otherwise it will cause a memory leak.
typedef struct StringSeq
{
    dal_string_t* strs;
    uint64_t length;
    uint64_t capacity;
} StringSeq_t;

int string_seq_init(StringSeq_t* str_seq, uint64_t size);
int string_seq_reset(StringSeq_t* str_seq);
int string_seq_clear(StringSeq_t* str_seq);
int string_seq_expansion(StringSeq_t* str_seq, uint64_t capacity);
int string_seq_push(StringSeq_t* str_seq, dal_string_t* str);
int string_seq_pop(StringSeq_t* str_seq);
uint64_t string_seq_size(StringSeq_t* str_seq);
int string_seq_get(StringSeq_t* str_seq, dal_string_t* str, int index);
int string_seq_set(StringSeq_t* str_seq, dal_string_t* str, int index);

#define FOR_ALL_STRING(str_seq, str, operations)                                                   \
    for (uint64_t index = 0; index < (str_seq)->length; ++index) {                                 \
        dal_string_t str = (str_seq)->strs[index];                                                 \
        operations;                                                                                \
    }

typedef struct dal_stringseq {
  uint32_t n;
  char **strs;
} dal_stringseq_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_STRING_SEQUENCE_H_