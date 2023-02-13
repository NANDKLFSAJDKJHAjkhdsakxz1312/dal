#ifndef __ERROR_HANDLING_H__
#define __ERROR_HANDLING_H__

#ifdef __cplusplus
extern "C"
{
#endif

#define HMW_CHECK_ARGUMENT_FOR_NULL(arg, ret) \
    HMW_CHECK_FOR_NULL_WITH_MSG( \
        arg, #arg "argument is null", \
        return ret)

#define HMW_CHECK_FOR_NULL_WITH_MSG(value, msg, proc) \
    do { \
        if (NULL == value) { \
            HMW_SET_ERROR_MSG(msg); \
            proc; \
        } \
    } while (0)

#define HMW_SET_ERROR_MSG(msg)

#ifdef __cplusplus
}
#endif

#endif  // __ERROR_HANDLING_H__