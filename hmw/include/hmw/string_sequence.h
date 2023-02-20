#ifndef _HMW_STRING_SEQUENCE_H_
#define _HMW_STRING_SEQUENCE_H_
#include <stdint.h>
#include <stddef.h>

#include "hmw_string.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define DEFAULT_STR_SEQ_CAPACITY 0xff

typedef struct StringSeq
{
    string_t * strs;
    uint64_t length;
    uint64_t capacity;
} StringSeq_t;

int string_seq_init(StringSeq_t* str_seq, uint64_t size);
int string_seq_reset(StringSeq_t* str_seq);
int string_seq_clear(StringSeq_t* str_seq);
int string_seq_expansion(StringSeq_t* str_seq, uint64_t capacity);
int string_seq_push(StringSeq_t* str_seq, string_t * str);
int string_seq_pop(StringSeq_t* str_seq);
uint64_t string_seq_size(StringSeq_t* str_seq);
int string_seq_get(StringSeq_t* str_seq, string_t * str, int index);
int string_seq_set(StringSeq_t* str_seq, string_t * str, int index);

#define FOR_ALL_STRING(str_seq, str, operations)                 \
    for (uint64_t index = 0; index < (str_seq)->length; ++index) \
    {                                                            \
        string_t str = (str_seq)->strs[index];               \
        operations;                                              \
    }


#ifdef __cplusplus
}
#endif

#endif // _HMW_STRING_SEQUENCE_H_