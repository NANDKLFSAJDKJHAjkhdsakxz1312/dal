#ifndef HMW_QOS_DESCRIPTOR_H_
#define HMW_QOS_DESCRIPTOR_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/types.h"

static const hmw_qos_descriptor_t hmw_qos_descriptor_default =
{
    RMW_QOS_POLICY_HISTORY_KEEP_LAST,
    RMW_QOS_POLICY_RELIABILITY_RELIABLE,
    RMW_QOS_POLICY_DURABILITY_VOLATILE
};

#ifdef __cplusplus
}
#endif

#endif  // HMW_QOS_DESCRIPTOR_H_
