#ifndef HMW_RET_TYPES_H_
#define HMW_RET_TYPES_H_

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum ReturnCode_e {
    RETCODE_OK = 0,
    RETCODE_ERROR = 1,
    RETCODE_UNSUPPORTED = 2,
    RETCODE_BAD_PARAMETER = 3,
    RETCODE_PRECONDITION_NOT_MET = 4,
    RETCODE_OUT_OF_RESOURCES = 5,
    RETCODE_NOT_ENABLED = 6,
    RETCODE_IMMUTABLE_POLICY = 7,
    RETCODE_INCONSISTENT_POLICY = 8,
    RETCODE_ALREADY_DELETED = 9,
    RETCODE_TIMEOUT = 10,
    RETCODE_NO_DATA = 11,
    RETCODE_ILLEGAL_OPERATION = 12,
    RETCODE_INVALID_ARGUMENT = 13
} hmw_ret_t;

#ifdef __cplusplus
}
#endif

#endif  // HMW_RET_TYPES_H_
