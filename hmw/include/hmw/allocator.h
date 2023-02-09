#ifndef HMW_ALLOCATORS_H_
#define HMW_ALLOCATORS_H_

#include "hmw/types.h"

#ifdef __cplusplus
extern "C"
{
#endif

void * hmw_allocate(size_t size);
void hmw_free(void * ptr);

#ifdef __cplusplus
}
#endif

#endif  // HMW_ALLOCATORS_H_
