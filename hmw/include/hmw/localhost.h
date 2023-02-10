#ifndef HMW__LOCALHOST_H_
#define HMW__LOCALHOST_H_

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum hmw_localhost_only_e
{
  HMW_LOCALHOST_ONLY_DEFAULT = 0,
  HMW_LOCALHOST_ONLY_ENABLED = 1,
  HMW_LOCALHOST_ONLY_DISABLED = 2,
} hmw_localhost_only_t;

#ifdef __cplusplus
}
#endif

#endif  // HMW__LOCALHOST_H_
