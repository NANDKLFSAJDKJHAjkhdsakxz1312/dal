#ifndef HMW_EVENT_H_
#define HMW_EVENT_H_

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef void (* hmw_event_callback_t)(const void * user_data, size_t number_of_events);

#ifdef __cplusplus
}
#endif

#endif  // HMW_EVENT_H_
