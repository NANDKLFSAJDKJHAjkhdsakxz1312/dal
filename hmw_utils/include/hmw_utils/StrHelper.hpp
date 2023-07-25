
#ifndef HMW_UTILS__STRDUP_H_
#define HMW_UTILS__STRDUP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

char* hmw_strdup(const char* s);
void hmw_strfree(char* s);

#ifdef __cplusplus
}
#endif

#endif  // HMW_UTILS__STRDUP_H_
