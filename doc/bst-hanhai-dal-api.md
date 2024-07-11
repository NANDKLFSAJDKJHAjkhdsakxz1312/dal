# dal模块 - API定义

## 简介

dal中定义了DDS规格（最新v1.4）中所有的API，dal实现层按需实现部分API。

由于DDS规格中定义的API数量较多，本文档中维护每个dal实现层已经实现的API的范围。



## 数据结构

### qos策略

以datareader的QoS策略为例，其中包含了多项策略，用户可自定设置。

```c++
typedef struct dal_datareader_qos_t
{
    dal_durability_qos_policy_t durability;
    dal_deadline_qos_policy_t deadline;
    dal_latency_budget_qos_policy_t latency_budget;
    dal_liveliness_qos_policy_t liveliness;
    dal_reliability_qos_policy_t reliability;
    dal_destination_order_qos_policy_t destination_order;
    dal_history_qos_policy_t history;
    dal_resource_limits_qos_policy_t resource_limits;
    dal_user_data_qos_policy_t user_data;
    dal_ownership_qos_policy_t ownership;
    dal_time_based_filter_qos_policy_t time_based_filter;
    dal_reader_data_lifecycle_qos_policy_t reader_data_lifecycle;
} dal_datareader_qos_t;
```

dal针对所有entity，均提供了获取默认QoS策略（dds v1.4协议中规定的默认策略）对象的函数。例如，针对datareader，提供了create_default_datawriter_qos函数，用户可在此基础上进行修改，并在创建entity时传入即可生效。函数具体定义见API章节。

如果用户在创建entity时不希望针对QoS策略做任何更改，建议直接传入宏：DAL_DATAREADER_QOS_DEFAULT

可使用的默认QoS策略的宏定义：

```
DAL_PARTICIPANT_QOS_DEFAULT
DAL_TOPIC_QOS_DEFAULT
DAL_PUBLISHER_QOS_DEFAULT
DAL_SUBSCRIBER_QOS_DEFAULT
DAL_DATAWRITER_QOS_DEFAULT
DAL_DATAREADER_QOS_DEFAULT
```



### listener

在DDS规格中，创建entity时可传入listener，用于监听特定事件。每种entity都有可监听的事件，在dal中，通过listener_callbacks结构体来表示某个entity的listener触发事件的回调函数的指针。以dal_datareader_listener_callbacks_t为例：

```c++
// User must init callbacks' memory to 0 before using.
typedef struct dal_datareader_listener_callbacks_s
{
    void (*on_requested_deadline_missed)(dal_datareader_t*,
                                         dal_requested_deadline_missed_status_t*,
                                         void*);
    void (*on_requested_incompatible_qos)(dal_datareader_t*,
                                          dal_requested_incompatible_qos_status_t*,
                                          void*);
    void (*on_sample_rejected)(dal_datareader_t*, dal_sample_rejected_status_t*, void*);
    void (*on_liveliness_changed)(dal_datareader_t*, dal_liveliness_changed_status_t*, void*);
    void (*on_data_available)(dal_datareader_t*, void*);
    void (*on_subscription_matched)(dal_datareader_t*, dal_subscription_matched_status_t*, void*);
    void (*on_sample_lost)(dal_datareader_t*, dal_sample_lost_status_t*, void*);

    // offer callbacks the ability to access external resources, like binding
    // parameters;
    void* data_;
} dal_datareader_listener_callbacks_t;
```

例如，用户希望创建的datareader监听`on_data_available`事件（接收到数据时触发），一个简易使用示例可参见《UserGuide.md》的test_listener章节。

此外，listener_callbacks结构体提供了一个`data_`字段，此字段为用户提供了在事件触发时的回调函数中访问外部资源的能力，用户只需在创建listener_callbacks结构体后将`data_`指针指向某个对象，然后在回调函数中最后一个`void*`类型的参数中获取此对象即可。简单示例：

```c++
dal_datareader_listener_callbacks_t reader_callbacks = {0};
reader_callbacks.on_data_available = &on_data_available_callback;
reader_callbacks.data_ = new Object(); // step1
dal_datareader_listener_t* reader_listener = dal_create_datareader_listener(reader_callbacks);

...
    
void on_data_available_callback(dal_datareader_t* reader, void* data)
{
    Object* obj = (Object*) data; // step2
}
```

注：用户创建listener_callbacks对象后，应将其初始化为0后再使用。



### status mask

在DDS规格中，对于entity，如果希望使用listener监听到某类事件，还需设置正确的status mask。例如，如果datareader期望监听到`on_data_available`事件，在创建datareader时，传入的status mask的DAL_DATA_ON_READERS_STATUS比特位需要置为1。否则此事件的回调函数不会被触发。

在创建entity时，如果不希望监听任何事件，可以设置：`DAL_NONE_STATUS`。

在创建entity时，如果不希望屏蔽任何事件，可以设置：`DAL_ANY_STATUS`。

用户也可以自行指定监听哪些事件，只需将感兴趣的事件用`|`连接后，传入创建entity的api即可。dal提供的status包括：

```
DAL_INCONSISTENT_TOPIC_STATUS
DAL_OFFERED_DEADLINE_MISSED_STATUS
DAL_REQUESTED_DEADLINE_MISSED_STATUS
DAL_OFFERED_INCOMPATIBLE_QOS_STATUS
DAL_REQUESTED_INCOMPATIBLE_QOS_STATUS
DAL_SAMPLE_LOST_STATUS
DAL_SAMPLE_REJECTED_STATUS
DAL_DATA_ON_READERS_STATUS
DAL_DATA_AVAILABLE_STATUS
DAL_LIVELINESS_LOST_STATUS
DAL_LIVELINESS_CHANGED_STATUS
DAL_PUBLICATION_MATCHED_STATUS
DAL_SUBSCRIPTION_MATCHED_STATUS
```



## DDS API

### dal_create_domain_participant

| 函数原型 | dal_domain_participant_t* dal_create_domain_participant(<br/>    dal_domain_id domain_id,<br/>    dal_domain_participant_qos_t* qos,<br/>    dal_domain_participant_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_id ：指定participant的domainId，范围为[0, 160]<br/>@dal_domain_participant_qos_t：指定participant的Qos，提供默认Qos<br/>@dal_domain_participant_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_domain_participant_t的指针。若返回值为空，表示创建particiapnt失败 |
| 错误码   | 无                                                           |
| 描述     | 创建domain_participant                                       |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_create_domain_participant_with_profile

| 函数原型 | dal_domain_participant_t* dal_create_domain_participant_with_profile(<br/>    dal_domain_id domain_id,<br/>    dal_domain_participant_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_domain_participant_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_id ：指定participant的domainId，范围为[0, 160]<br/>@dal_domain_participant_qos_t：指定participant的Qos，提供默认Qos<br/>@profile_name：指定participant的qos_profile名，如果qos_profile生效，则忽略传入的dal_domain_participant_qos_t<br/>@dal_domain_participant_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_domain_participant_t的指针。若返回值为空，表示创建particiapnt失败 |
| 错误码   | 无                                                           |
| 描述     | 创建domain_participant，并指定qos_profile名                  |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_delete_domain_participant

| 函数原型 | dal_ret_t dal_delete_domain_participant(dal_domain_participant_t* participant); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：已创建的domain_participant的指针  |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除domain_participant                                       |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_publisher

| 函数原型 | dal_publisher_t* dal_domain_participant_create_publisher(<br/>    dal_domain_participant_t* participant,<br/>    dal_publisher_qos_t* qos,<br/>    dal_publisher_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_publisher_qos_t：指定publisher的Qos，提供默认Qos<br/>@dal_publisher_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_publisher_t的指针。若返回值为空，表示创建publisher失败 |
| 错误码   | 无                                                           |
| 描述     | 创建publisher                                                |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_publisher_with_profile

| 函数原型 | dal_publisher_t* dal_domain_participant_create_publisher(<br/>    dal_domain_participant_t* participant,<br/>    dal_publisher_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_publisher_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_publisher_qos_t：指定publisher的Qos，提供默认Qos<br/>@profile_name：指定publisher的qos_profile名，如果qos_profile生效，则忽略传入的dal_publisher_qos_t<br/>@dal_publisher_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_publisher_t的指针。若返回值为空，表示创建publisher失败 |
| 错误码   | 无                                                           |
| 描述     | 创建publisher，并指定qos_profile名                           |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_delete_publisher

| 函数原型 | dal_ret_t dal_domain_participant_create_publisher(<br/>    dal_domain_participant_t* participant,<br/>    dal_publisher_t* pub |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_publisher_t：指定要删除的publisher |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除publisher                                                |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_subscriber

| 函数原型 | dal_subscriber_t* dal_domain_participant_create_subscriber(<br/>    dal_domain_participant_t* participant,<br/>    dal_subscriber_qos_t* qos,<br/>    dal_subscriber_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_subscriber_qos_t：指定subscriber的Qos，提供默认Qos<br/>@dal_subscriber_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_subscriber_t的指针。若返回值为空，表示创建subscriber失败 |
| 错误码   | 无                                                           |
| 描述     | 创建subscriber                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_subscriber_with_profile

| 函数原型 | dal_subscriber_t* dal_domain_participant_create_subscriber(<br/>    dal_domain_participant_t* participant,<br/>    dal_subscriber_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_subscriber_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_subscriber_qos_t：指定subscriber的Qos，提供默认Qos<br/>@profile_name：指定subscriber的qos_profile名，如果qos_profile生效，则忽略传入的dal_subscriber_qos_t<br/>@dal_subscriber_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_subscriber_t的指针。若返回值为空，表示创建subscriber失败 |
| 错误码   | 无                                                           |
| 描述     | 创建subscriber，并指定qos_profile名                          |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_delete_subscriber

| 函数原型 | dal_ret_t dal_domain_participant_delete_subscriber(<br/>    dal_domain_participant_t* participant,<br/>    dal_subscriber_t* sub |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_subscriber_t：指定要删除的publisher |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除subscriber                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_topic

| 函数原型 | dal_topic_t* dal_domain_participant_create_topic(dal_domain_participant_t* participant,<br/>    const char* topic_name,<br/>    const char* type_name,<br/>    dal_topic_qos_t* qos,<br/>    dal_topic_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @topic_name：topic名，要求非空<br/>@type_name：topic对应的type名，要求非空。应通过dal_type_support_get_type_name函数进行获取<br/>@dal_topic_qos_t：指定topic的Qos，提供默认Qos<br/>@dal_topic_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_topic_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建topic                                                    |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_topic_with_profile

| 函数原型 | dal_topic_t* dal_domain_participant_create_topic(dal_domain_participant_t* participant,<br/>    const char* topic_name,<br/>    const char* type_name,<br/>    dal_topic_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_topic_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @topic_name：topic名，要求非空<br/>@type_name：topic对应的type名，要求非空。应通过dal_type_support_get_type_name函数进行获取<br/>@dal_topic_qos_t：指定topic的Qos，提供默认Qos<br/>@profile_name：指定topic的qos_profile名，如果qos_profile生效，则忽略传入的dal_topic_qos_t<br/>@dal_topic_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_topic_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建topic，并指定qos_profile名                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_delete_topic

| 函数原型 | dal_ret_t dal_domain_participant_delete_topic(<br/>    dal_domain_participant_t* participant,<br/>    dal_topic_t* topic |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_topic_t：指定要删除的topic |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除topic                                                    |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_publisher_create_datawriter

| 函数原型 | dal_datawriter_t* dal_publisher_create_datawriter(<br/>    dal_publisher_t* pub,<br/>    dal_topic_t* topic,<br/>    dal_datawriter_qos_t* qos,<br/>    dal_datawriter_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_publisher_t：用于创建datawriter的publisher<br/>@dal_topic_t：用于创建datawriter的topic<br/>@dal_datawriter_qos_t：指定datawriter的Qos，提供默认Qos<br/>@dal_datawriter_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_datawriter_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datawriter                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_publisher_create_datawriter_with_profile

| 函数原型 | dal_datawriter_t* dal_publisher_create_datawriter(<br/>    dal_publisher_t* pub,<br/>    dal_topic_t* topic,<br/>    dal_datawriter_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_datawriter_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_publisher_t：用于创建datawriter的publisher<br/>@dal_topic_t：用于创建datawriter的topic<br/>@dal_datawriter_qos_t：指定datawriter的Qos，提供默认Qos<br/>@profile_name：指定datawriter的qos_profile名，如果qos_profile生效，则忽略传入的dal_datawriter_qos_t<br/>@dal_datawriter_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_datawriter_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datawriter，并指定qos_profile名                          |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_publisher_delete_datawriter

| 函数原型 | dal_ret_t dal_publisher_delete_datawriter(<br/>    dal_publisher_t* pub,<br/>    dal_datawriter_t* writer |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_publisher_t：指定创建datawriter的publisher<br/>@dal_datawriter_t：指定要删除的datawriter |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除datawriter                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_subscriber_create_datareader

| 函数原型 | dal_datareader_t* dal_subscriber_create_datareader(<br/>    dal_subscriber_t* sub,<br/>    dal_topic_description_t* topic,<br/>    dal_datareader_qos_t* qos,<br/>    dal_datareader_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_subscriber_t：用于创建datareader的subscriber<br/>@dal_topic_description_t：用于创建datareader的topic<br/>@dal_datareader_qos_t：指定datareader的Qos，提供默认Qos<br/>@dal_datareader_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_datareader_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datareader                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_subscriber_create_datareader_with_profile

| 函数原型 | dal_datareader_t* dal_subscriber_create_datareader(<br/>    dal_subscriber_t* sub,<br/>    dal_topic_description_t* topic,<br/>    dal_datareader_qos_t* qos,<br/>    const char* profile_name,<br/>    dal_datareader_listener_t* listener,<br/>    dal_status_mask_t mask); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_subscriber_t：用于创建datareader的subscriber<br/>@dal_topic_description_t：用于创建datareader的topic<br/>@dal_datareader_qos_t：指定datareader的Qos，提供默认Qos<br/>@profile_name：指定datareader的qos_profile名，如果qos_profile生效，则忽略传入的dal_datareader_qos_t<br/>@dal_datareader_listener_t：指定监听事件，如果不监听任何事件，可传NULL<br/>@dal_status_mask_t ：指定监听事件的mask，mask中被屏蔽的事件将不会触发回调 |
| 返回值   | 返回一个指向dal_datareader_t的指针。若返回值为空，表示创建topic失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datareader，并指定qos_profile名                          |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_subscriber_delete_datareader

| 函数原型 | dal_ret_t dal_subscriber_delete_datareader(<br/>    dal_subscriber_t* sub,<br/>    dal_datareader_t* datareader |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_subscriber_t：指定创建datareader的subscriber<br/>@dal_datareader_t：指定要删除的datareader |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除datareader                                               |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_domain_participant_create_service

| 函数原型 | dal_service_t* dal_domain_participant_create_service(<br/>    dal_domain_participant_t* participant,<br/>    const char* service_name,<br/>    const char* request_reader_type_name,<br/>    const char* response_writer_type_name,<br/>    dal_datareader_qos_t* request_reader_qos,<br/>    dal_datawriter_qos_t* response_writer_qos); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@service_name：service名<br/>@request_reader_type_name：request类型名，通过dal_type_support_get_type_name获取<br/>@response_writer_type_name：response类型名，通过dal_type_support_get_type_name获取<br/>@dal_datareader_qos_t：接收request的datareader的Qos策略<br/>@dal_datawriter_qos_t：发送response的datawriter的Qos策略 |
| 返回值   | 返回一个指向dal_service_t的指针。若返回值为空，表示创建service失败 |
| 错误码   | 无                                                           |
| 描述     | 创建service                                                  |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_service_with_profile

| 函数原型 | dal_service_t* dal_domain_participant_create_service(<br/>    dal_domain_participant_t* participant,<br/>    const char* service_name,<br/>    const char* request_reader_type_name,<br/>    const char* response_writer_type_name,<br/>    dal_datareader_qos_t* request_reader_qos,<br/>    dal_datawriter_qos_t* response_writer_qos,<br/>    const char* request_reader_profile_name,<br/>    const char* response_writer_profile_name); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@service_name：service名<br/>@request_reader_type_name：request类型名，通过dal_type_support_get_type_name获取<br/>@response_writer_type_name：response类型名，通过dal_type_support_get_type_name获取<br/>@dal_datareader_qos_t：接收request的datareader的Qos策略<br/>@dal_datawriter_qos_t：发送response的datawriter的Qos策略<br/>@request_reader_profile_name：接收request的datareader的qos_profile，如果qos_profile生效，则忽略传入的dal_datareader_qos_t<br/>@response_writer_profile_name：发送response的datawriter的qos_profile，如果qos_profile生效，则忽略传入的dal_datawriter_qos_t |
| 返回值   | 返回一个指向dal_service_t的指针。若返回值为空，表示创建service失败 |
| 错误码   | 无                                                           |
| 描述     | 创建service，并指定request_reader和response_writer的qos_profile |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_delete_service

| 函数原型 | dal_ret_t dal_domain_participant_delete_service(dal_domain_participant_t* participant,<br/>    dal_service_t* service); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_service_t：指定要删除的service |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除service                                                  |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_client

| 函数原型 | dal_client_t* dal_domain_participant_create_client(<br/>    dal_domain_participant_t* participant,<br/>    const char* service_name,<br/>    const char* request_writer_type_name,<br/>    const char* response_reader_type_name,<br/>    dal_datawriter_qos_t* request_writer_qos,<br/>    dal_datareader_qos_t* response_reader_qos); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@service_name：service名<br/>@request_writer_type_name：request类型名，通过dal_type_support_get_type_name获取<br/>@response_reader_type_name：response类型名，通过dal_type_support_get_type_name获取<br/>@dal_datawriter_qos_t：发送request的datawriter的Qos策略<br/>@dal_datareader_qos_t：接收response的datareader的Qos策略 |
| 返回值   | 返回一个指向dal_client_t的指针。若返回值为空，表示创建client失败 |
| 错误码   | 无                                                           |
| 描述     | 创建client                                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_create_client_with_profile

| 函数原型 | dal_client_t* dal_domain_participant_create_client_with_profile(<br/>    dal_domain_participant_t* participant,<br/>    const char* service_name,<br/>    const char* request_writer_type_name,<br/>    const char* response_reader_type_name,<br/>    dal_datawriter_qos_t* request_writer_qos,<br/>    dal_datareader_qos_t* response_reader_qos,<br/>    const char* request_writer_profile_name,<br/>    const char* response_reader_profile_name); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@service_name：service名<br/>@request_writer_type_name：request类型名，通过dal_type_support_get_type_name获取<br/>@response_reader_type_name：response类型名，通过dal_type_support_get_type_name获取<br/>@dal_datawriter_qos_t：发送request的datawriter的Qos策略<br/>@dal_datareader_qos_t：接收response的datareader的Qos策略<br/>@request_writer_profile_name：发送request的datawriter的qos_profile，如果qos_profile生效，则忽略传入的dal_datawriter_qos_t<br/>@response_reader_profile_name：接收response的datareader的qos_profile，如果qos_profile生效，则忽略传入的dal_datareader_qos_t |
| 返回值   | 返回一个指向dal_client_t的指针。若返回值为空，表示创建client失败 |
| 错误码   | 无                                                           |
| 描述     | 创建client，并指定request_writer和response_reader的qos_profile |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_domain_participant_delete_client

| 函数原型 | dal_ret_t dal_domain_participant_delete_client(dal_domain_participant_t* participant,<br/>    dal_client_t* client); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_t：指定participant<br/>@dal_client_t：指定要删除的client |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除client                                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_create_domain_participant_listener

| 函数原型 | dal_domain_participant_listener_t* dal_create_domain_participant_listener(<br>    dal_domain_participant_listener_callbacks_t callbacks); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_listener_callbacks_t ：封装domain_pariticipant的listener所有回调的函数指针的结构体 |
| 返回值   | 返回一个指向dal_domain_participant_listener_t的指针。若返回值为空，表示创建listener失败 |
| 错误码   | 无                                                           |
| 描述     | 创建domain_participant_listener                              |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_delete_domain_participant_listener

| 函数原型 | dal_ret_t dal_delete_domain_participant_listener(<br/>    dal_domain_participant_listener_t* listener) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_listener_t：待删除的domain_participant_listener |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除domain_participant_listener                              |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_domain_participant_listener_set_participant_monitor_callback

| 函数原型 | void dal_domain_participant_listener_set_participant_monitor_callback(<br>    dal_domain_participant_listener_t* listener,<br/>    dal_participant_monitor_callback callback,<br/>    void* callback_data); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_domain_participant_listener_t：domain_participant的listener<br/>@dal_participant_monitor_callback ：监控participant上下线的回调函数<br/>@void\*：封装传入回调函数的所有变量 |
| 返回值   | 无                                                           |
| 错误码   | 无                                                           |
| 描述     | 为participant listener设置监控domain内其他participant上下线的回调函数，以及需要传入回调函数所需的变量 |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/domain_participant.h                         |
| 链接库   | dal                                                          |

### dal_create_datareader_listener

| 函数原型 | dal_datareader_listener_t* dal_create_datareader_listener(<br>    dal_datareader_listener_callbacks_t callbacks); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datareader_listener_callbacks_t：封装datareader的listener所有回调的函数指针的结构体 |
| 返回值   | 返回一个指向dal_datareader_listener_t的指针。若返回值为空，表示创建listener失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datareader_listener                                      |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_delete_datareader_listener

| 函数原型 | dal_ret_t dal_delete_datareader_listener(<br/>    dal_datareader_listener_t* listener) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datareader_listener_t：待删除的datareader的listener     |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除datareader的listener                                     |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_create_datawriter_listener

| 函数原型 | dal_datawriter_listener_t* dal_create_datawriter_listener(<br>    dal_datawriter_listener_callbacks_tcallbacks); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datawriter_listener_callbacks_t：封装datwriter的listener所有回调的函数指针的结构体 |
| 返回值   | 返回一个指向dal_datawriter_listener_t的指针。若返回值为空，表示创建listener失败 |
| 错误码   | 无                                                           |
| 描述     | 创建datawriter_listener                                      |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_delete_datawriter_listener

| 函数原型 | dal_ret_t dal_delete_datawriter_listener(<br/>    dal_datawriter_listener_t* listener) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datwriter_listener_t：待删除的datawriter的listener      |
| 返回值   | 若删除成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：删除失败                                  |
| 描述     | 删除datawriter的listener                                     |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_datareader_take_next_sample

| 函数原型 | dal_ret_t dal_datareader_take_next_sample(<br/>    dal_datareader_t* reader<br>    Data data_value<br>    dal_sample_info_t* sample_info) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datareader_t：接收数据的datareader<br>@Data ：接收数据的指针<br>@dal_sample_info_t：接收的数据携带的sample_info |
| 返回值   | 若接收成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：接收失败                                  |
| 描述     | 从datareader接受一个Data                                     |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/subscriber.h                                 |
| 链接库   | dal                                                          |

### dal_datawriter_write

| 函数原型 | dal_ret_t dal_datawriter_write(<br/>    dal_datawriter_t* writer<br>    Data instance_data<br>    dal_instance_handle_t handle) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datawriter_t：发送数据的datawriter<br>@Data ：发送数据的指针<br>@dal_instance_handle_t ：发送的数据携带的sample_info |
| 返回值   | 若发送成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：发送失败                                  |
| 描述     | 从datawriter发送一个Data                                     |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_datawriter_write_with_params

| 函数原型 | dal_ret_t dal_datawriter_write_with_params(<br/>    dal_datawriter_t* writer<br>    Data data<br>    dal_write_params_t* write_params) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_datawriter_t：发送数据的datawriter<br>@Data ：发送数据的指针<br>@dal_write_params_t：发送的数据携带的write_params |
| 返回值   | 若发送成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR：发送失败；DAL_RETCODE_UNSUPPORTED：不支持 |
| 描述     | 从datawriter发送一个Data，并携带参数。仅FastDDS支持此接口。其他DDS调用将返回DAL_RETCODE_UNSUPPORTED |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/publisher.h                                  |
| 链接库   | dal                                                          |

### dal_create_type_support

| 函数原型 | dal_type_support_t* dal_create_type_support(void* type)      |
| :------- | :----------------------------------------------------------- |
| 参数     | @void*：通过生成的数据类型，调用其FullyQualifiedName()函数获取类型名 |
| 返回值   | type_support抽象数据结构，可用于创建Topic                    |
| 错误码   | 无                                                           |
| 描述     | 传入表示数据类型的相关信息，创建type_support抽象数据结构，用于创建Topic |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/topic.h                                      |
| 链接库   | dal                                                          |

### dal_delete_type_support

| 函数原型 | void dal_delete_type_support(dal_type_support_t* ts)       |
| :------- | :--------------------------------------------------------- |
| 参数     | @dal_type_support_t*：传入待删除的type_support抽象数据结构 |
| 返回值   | 无                                                         |
| 错误码   | 无                                                         |
| 描述     | 删除的type_support抽象数据结构                             |
| 状态     | Release                                                    |
| 头文件   | dal/include/dal/topic.h                                    |
| 链接库   | dal                                                        |

### dal_type_support_get_type_name

| 函数原型 | const char* dal_type_support_get_type_name(dal_type_support_t* ts) |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_type_support_t*：传入type_support抽象数据结构           |
| 返回值   | 用于表示数据类型的名称                                       |
| 错误码   | 无                                                           |
| 描述     | 获取用于表示数据类型的名称                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/topic.h                                      |
| 链接库   | dal                                                          |

### dal_get_identifier

| 函数原型 | const char* dal_get_identifier()            |
| :------- | :------------------------------------------ |
| 参数     | 无                                          |
| 返回值   | 当前dds类型：如"FASTDDS"，"GREENSTONEDDS"等 |
| 错误码   | 无                                          |
| 描述     | 获取当前dds数据类型                         |
| 状态     | Release                                     |
| 头文件   | dal/include/dal/identifier.h                |
| 链接库   | dal                                         |

### dal_load_config_from_path

| 函数原型 | dal_ret_t dal_load_config_from_path(const char* path, void* config) |
| :------- | :----------------------------------------------------------- |
| 参数     | @path：dds配置文件路径<br>@config：泛型指针，预留            |
| 返回值   | 若加载配置文件成功，返回DAL_RETCODE_OK，否则返回错误码       |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | 各dds加载配置文件                                            |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/config_loader.h                              |
| 链接库   | dal                                                          |

### dal_type_support_register_type

| 函数原型 | dal_ret_t dal_type_support_register_type(<br>    dal_type_support_t* ts,<br/>    dal_domain_participant_t* participant,<br/>    const char* type_name); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_type_support_t：待注册的类型的typesupport <br/>@dal_domain_participant_t：注册类型的participant<br/>@const char\*：类型名，可以通过dal_type_support_get_type_name函数进行获取 |
| 返回值   | 若注册成功，返回DAL_RETCODE_OK，否则返回错误码               |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | 将type_support注册到participant上                            |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/topic.h                                      |
| 链接库   | dal                                                          |

### dal_service_take_request

| 函数原型 | dal_ret_t dal_service_take_request(<br>    dal_service_t* service,<br/>    dal_service_info_t* request_header,<br/>    void* request,<br/>    bool* taken); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_service_t：service <br/>@dal_service_info_t：包含本次获取request同时获取的元数据，携带client的信息<br/>@request：request类型的指针，若获取成功，将传出request类型的对象<br/>@taken：如果为true，表示获取request成功，反之表示失败 |
| 返回值   | 若service获取request成功，返回DAL_RETCODE_OK，否则返回错误码 |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | service获取request                                           |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/service.h                                    |
| 链接库   | dal                                                          |

### dal_service_send_response

| 函数原型 | dal_ret_t dal_service_send_response(<br/>    dal_service_t* service,<br/>    dal_request_id_t* request_header,<br/>    void* response); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_service_t：service <br/>@dal_request_id_t：需传入dal_service_take_request返回的dal_service_info_t结构体中的dal_request_id_t，表示此响应给发送request的client，而非与本service匹配的所有client<br/>@response：response类型的指针，将指向的response对象进行发送 |
| 返回值   | 若service发送response成功，返回DAL_RETCODE_OK，否则返回错误码 |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | service发送response                                          |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/service.h                                    |
| 链接库   | dal                                                          |

### dal_service_set_on_request_callback

| 函数原型 | void dal_service_set_on_request_callback(<br/>    dal_service_t* service,<br/>    dal_service_on_request_t on_request,<br/>    const void* user_data); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_service_t：service <br/>@dal_service_on_request_t：为类型为`typedef void (*dal_service_on_request_t)(const void* *user_data*);`的函数指针<br/>@user_data：void*类型指针，在此传入的指针可在callback被调用时访问到 |
| 返回值   | 无                                                           |
| 错误码   | 无                                                           |
| 描述     | 为service设置接收到request时的callback                       |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/service.h                                    |
| 链接库   | dal                                                          |

### dal_client_send_request

| 函数原型 | dal_ret_t dal_client_send_request(dal_client_t* client, void* request); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_client_t：client <br/>@request：request类型的指针，指向待发送的request对象 |
| 返回值   | 若client发送request成功，返回DAL_RETCODE_OK，否则返回错误码  |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | client发送request                                            |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/client.h                                     |
| 链接库   | dal                                                          |

### dal_client_take_response

| 函数原型 | dal_ret_t dal_client_take_response(<br/>    dal_client_t* client,<br/>    dal_service_info_t* request_header,<br/>    void* response,<br/>    bool* taken); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_client_t：client<br/>@dal_service_info_t：携带service的信息<br/>@response：response类型的指针，若获取成功，将传出response类型的对象<br/>@taken：如果为true，表示获取response成功，反之表示失败 |
| 返回值   | 若clients获取response成功，返回DAL_RETCODE_OK，否则返回错误码 |
| 错误码   | DAL_RETCODE_ERROR                                            |
| 描述     | client获取response                                           |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/client.h                                     |
| 链接库   | dal                                                          |

### dal_client_set_on_response_callback

| 函数原型 | void dal_client_set_on_response_callback(<br/>    dal_client_t* client,<br/>    dal_client_on_response_t callback,<br/>    const void* user_data); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_client_t：client<br/>@dal_client_on_response_t：为类型为`typedef void (*dal_client_on_response_t)(const void* user_data);`的函数指针<br/>@user_data：void*类型的指针，在此传入的指针可在callback被调用时访问到 |
| 返回值   | 无                                                           |
| 错误码   | 无                                                           |
| 描述     | 为client设置接收到response时的callback                       |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/client.h                                     |
| 链接库   | dal                                                          |

### dal_client_check_server_is_available

| 函数原型 | dal_ret_t dal_client_check_server_is_available(dal_client_t* client, bool* available); |
| :------- | :----------------------------------------------------------- |
| 参数     | @dal_client_t：client<br/>@available：client匹配的service是否可用，返回true表示可用，反之不可用 |
| 返回值   | 无                                                           |
| 错误码   | 无                                                           |
| 描述     | 判断client是否已经连接上service                              |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/client.h                                     |
| 链接库   | dal                                                          |

## QoS相关API

### dal_create_default_participant_qos

| 函数原型 | dal_domain_participant_qos_t* dal_create_default_participant_qos(); |
| :------- | :----------------------------------------------------------- |
| 参数     | NA                                                           |
| 返回值   | 默认的participant QoS策略对象                                |
| 错误码   | NA                                                           |
| 描述     | 获取一个默认的participant QoS策略对象                        |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/qos_policy.h                                 |
| 链接库   | dal                                                          |

### dal_delete_participant_qos

| 函数原型 | void dal_delete_participant_qos(dal_domain_participant_qos_t* *qos*); |
| :------- | :----------------------------------------------------------- |
| 参数     | participant QoS策略对象                                      |
| 返回值   | NA                                                           |
| 错误码   | NA                                                           |
| 描述     | 删除participant QoS策略对象                                  |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/qos_policy.h                                 |
| 链接库   | dal                                                          |

### dal_create_default_topic_qos

| 函数原型 | dal_topic_qos_t* dal_create_default_topic_qos(); |
| :------- | :----------------------------------------------- |
| 参数     | NA                                               |
| 返回值   | 默认的topic QoS策略对象                          |
| 错误码   | NA                                               |
| 描述     | 获取一个默认的topic QoS策略对象                  |
| 状态     | Release                                          |
| 头文件   | dal/include/dal/qos_policy.h                     |
| 链接库   | dal                                              |

### dal_delete_topic_qos

| 函数原型 | void dal_delete_topic_qos(dal_topic_qos_t* *qos*); |
| :------- | :------------------------------------------------- |
| 参数     | topic QoS策略对象                                  |
| 返回值   | NA                                                 |
| 错误码   | NA                                                 |
| 描述     | 删除topic QoS策略对象                              |
| 状态     | Release                                            |
| 头文件   | dal/include/dal/qos_policy.h                       |
| 链接库   | dal                                                |

### dal_create_default_publisher_qos

| 函数原型 | dal_publisher_qos_t* dal_create_default_publisher_qos(); |
| :------- | :------------------------------------------------------- |
| 参数     | NA                                                       |
| 返回值   | 默认的publisher QoS策略对象                              |
| 错误码   | NA                                                       |
| 描述     | 获取一个默认的publisher QoS策略对象                      |
| 状态     | Release                                                  |
| 头文件   | dal/include/dal/qos_policy.h                             |
| 链接库   | dal                                                      |

### dal_delete_publisher_qos

| 函数原型 | void dal_delete_publisher_qos(dal_publisher_qos_t* *qos*); |
| :------- | :--------------------------------------------------------- |
| 参数     | publisher QoS策略对象                                      |
| 返回值   | NA                                                         |
| 错误码   | NA                                                         |
| 描述     | 删除publisher QoS策略对象                                  |
| 状态     | Release                                                    |
| 头文件   | dal/include/dal/qos_policy.h                               |
| 链接库   | dal                                                        |

### dal_create_default_subscriber_qos

| 函数原型 | dal_subscriber_qos_t* dal_create_default_subscriber_qos(); |
| :------- | :--------------------------------------------------------- |
| 参数     | NA                                                         |
| 返回值   | 默认的subscriber QoS策略对象                               |
| 错误码   | NA                                                         |
| 描述     | 获取一个默认的subscriber QoS策略对象                       |
| 状态     | Release                                                    |
| 头文件   | dal/include/dal/qos_policy.h                               |
| 链接库   | dal                                                        |

### dal_delete_subscriber_qos

| 函数原型 | void dal_delete_subscriber_qos(dal_subscriber_qos_t* *qos*); |
| :------- | :----------------------------------------------------------- |
| 参数     | subscriber QoS策略对象                                       |
| 返回值   | NA                                                           |
| 错误码   | NA                                                           |
| 描述     | 删除subscriber QoS策略对象                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/qos_policy.h                                 |
| 链接库   | dal                                                          |

### dal_create_default_datawriter_qos

| 函数原型 | dal_datawriter_qos_t* dal_create_default_datawriter_qos(); |
| :------- | :--------------------------------------------------------- |
| 参数     | NA                                                         |
| 返回值   | 默认的datawriter QoS策略对象                               |
| 错误码   | NA                                                         |
| 描述     | 获取一个默认的datawriter QoS策略对象                       |
| 状态     | Release                                                    |
| 头文件   | dal/include/dal/qos_policy.h                               |
| 链接库   | dal                                                        |

### dal_delete_datawriter_qos

| 函数原型 | void dal_delete_datawriter_qos(dal_datawriter_qos_t* *qos*); |
| :------- | :----------------------------------------------------------- |
| 参数     | datawriter QoS策略对象                                       |
| 返回值   | NA                                                           |
| 错误码   | NA                                                           |
| 描述     | 删除datawriter QoS策略对象                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/qos_policy.h                                 |
| 链接库   | dal                                                          |

### dal_create_default_datareader_qos

| 函数原型 | dal_datareader_qos_t* dal_create_default_datareader_qos(); |
| :------- | :--------------------------------------------------------- |
| 参数     | NA                                                         |
| 返回值   | 默认的datareader QoS策略对象                               |
| 错误码   | NA                                                         |
| 描述     | 获取一个默认的datareader QoS策略对象                       |
| 状态     | Release                                                    |
| 头文件   | dal/include/dal/qos_policy.h                               |
| 链接库   | dal                                                        |

### dal_delete_datareader_qos

| 函数原型 | void dal_delete_datareader_qos(dal_datareader_qos_t* *qos*); |
| :------- | :----------------------------------------------------------- |
| 参数     | datareader QoS策略对象                                       |
| 返回值   | NA                                                           |
| 错误码   | NA                                                           |
| 描述     | 删除datareader QoS策略对象                                   |
| 状态     | Release                                                      |
| 头文件   | dal/include/dal/qos_policy.h                                 |
| 链接库   | dal                                                          |

