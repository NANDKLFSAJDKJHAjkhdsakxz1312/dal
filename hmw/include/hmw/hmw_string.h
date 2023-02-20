#ifndef _HMW_STRING_H_
#define _HMW_STRING_H_
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct string
{
    char * str;
    uint64_t length;
} string_t;

#define RESET_STRING(obj)  \
    {                      \
        free((obj)->str);  \
        (obj)->length = 0; \
    }

#define SET_STRING(obj, c_str, len)             \
    {                                           \
        const char* tmp_c_str = (c_str);        \
        if ((obj)->str != NULL)                 \
        {                                       \
            RESET_STRING(obj);                  \
        }                                       \
        (obj)->str = (char *)malloc((len) + 1); \
        memcpy((obj)->str, (tmp_c_str), (len)); \
        (obj)->length = (len);                  \
    }


#ifdef __cplusplus
}
#endif


#endif // _HMW_STRING_H_