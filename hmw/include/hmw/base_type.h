#ifndef __HMW_BASE_TYPE__
#define __HMW_BASE_TYPE__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct Duration_t
{
    long sec;
    unsigned long nanosec;
} Duration_t;

typedef struct Time_t
{
    long sec;
    unsigned long nanosec;
} Time_t;

typedef uint8_t octet;
typedef uint8_t boolean;

#define SEQUENCE(type, capacity) \
    struct SEQUENCE_##type       \
    {                            \
        uint64_t len = 0;        \
        type value[capacity];    \
    }

#define HANDLE_TYPE_NATIVE long
typedef HANDLE_TYPE_NATIVE InstanceHandle_t;

#define STRING SEQUENCE(char, 255)

#ifdef __cplusplus
}
#endif

#endif // __HMW_BASE_TYPE__