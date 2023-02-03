#ifndef HMW_EVENT_H_
#define HMW_EVENT_H_

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum hmw_event_type_e
{
    // subscription events
    HMW_EVENT_LIVELINESS_CHANGED,
    HMW_EVENT_REQUESTED_DEADLINE_MISSED,
    HMW_EVENT_REQUESTED_QOS_INCOMPATIBLE,
    HMW_EVENT_MESSAGE_LOST,

    // publisher events
    HMW_EVENT_LIVELINESS_LOST,
    HMW_EVENT_OFFERED_DEADLINE_MISSED,
    HMW_EVENT_OFFERED_QOS_INCOMPATIBLE,

    // sentinel value
    HMW_EVENT_INVALID
} hmw_event_type_t;

// Define publisher/subscription events
typedef struct hmw_event_s
{
    const char * implementation_identifier;
    //publisher or subscriber.
    void * data;
    hmw_event_type_t event_type;
} hmw_event_t;


#ifdef __cplusplus
}
#endif

#endif  // HMW_EVENT_H_
