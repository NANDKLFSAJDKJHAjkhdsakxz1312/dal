#ifndef HMW_UTILS_H_
#define HMW_UTILS_H_

#include "hmw/types.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct hmw_utils_allocator_s
{
  void * (*allocate)(size_t size);
  void (* deallocate)(void * pointer);
  void * (*reallocate)(void * pointer, size_t size);
  void * (*zero_allocate)(size_t number_of_elements, size_t size_of_element);
} hmw_utils_allocator_t;

hmw_utils_allocator_t hmw_utils_get_allocator(void);


#ifdef __cplusplus
}
#endif

#endif  // HMW_UTILS_H_
