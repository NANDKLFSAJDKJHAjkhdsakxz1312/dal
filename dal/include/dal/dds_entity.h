#ifndef _DAL_DDS_ENTITY_H_
#define _DAL_DDS_ENTITY_H_

#ifdef __cpluspluss
extern "C" {
#endif

typedef struct dal_publisher_s
{
    void* handle_;
} dal_publisher_t;

typedef struct dal_datawriter_s
{
    void* handle_;
    const void* type_support_impl_;
} dal_datawriter_t;

typedef struct dal_publisher_listener_s
{
    void* handle_;
} dal_publisher_listener_t;

typedef struct dal_subscriber_s
{
    void* handle_;
} dal_subscriber_t;

typedef struct dal_datareader_s
{
    void* handle_;
    const void* type_support_impl_;
} dal_datareader_t;

typedef struct dal_subscriber_listener_s
{
    void* handle_;
} dal_subscriber_listener_t;

// TOPIC
typedef struct dal_topic_s
{
    void* handle_;
    const void* type_support_impl_;
} dal_topic_t;

typedef dal_topic_t dal_topic_description_t;

typedef struct dal_topic_listener_s
{
    void* handle_;
} dal_topic_listener_t;

#ifdef __cpluspluss
}
#endif

#endif  // _DAL_DDS_ENTITY_H_