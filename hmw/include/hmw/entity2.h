typedef SEQUENCE(InstanceHandle, 1024) InstanceHandleSeq;
typedef SEQUENCE(Data, 1024) DataSeq;
typedef SEQUENCE(SampleInfo, 1024) SampleInfoSeq;
typedef SEQUENCE(DataReaderInfo, 1024) DataReaderSeq;

typedef struct Subscriber {
    void * handle;
};

DataReader * create_datareader(Subscriber * sub, TopicDescription * topic, DataReaderQos * qos, DataReaderListener * listener, StatusMask mask);
ReturnCode_t delete_datareader(Subscriber * sub, DataReader * datareader);
ReturnCode_t delete_contained_entities(Subscriber * sub);
DataReader * lookup_datareader(Subscriber * sub, STRING topic_name); // TODO
ReturnCode_t get_datareaders(Subscriber * sub, DataReaderSeq readers, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t notify_datareaders(Subscriber * sub);
ReturnCode_t set_qos(Subscriber * sub, SubscriberQos * qos);
ReturnCode_t get_qos(Subscriber * sub, SubscriberQos * qos);
ReturnCode_t set_listener(Subscriber * sub, SubscriberListener * listener, StatusMask mask);
SubscriberListener * get_listener(Subscriber * sub);
ReturnCode_t begin_access(Subscriber * sub);
ReturnCode_t end_access(Subscriber * sub);
DomainParticipant * get_participant(Subscriber * sub);
ReturnCode_t set_default_datareader_qos(Subscriber * sub, DataReaderQos * qos);
ReturnCode_t get_default_datareader_qos(Subscriber * sub, DataReaderQos * qos);
ReturnCode_t copy_from_topic_qos(Subscriber * sub, DataReaderQos * datareader_qos, TopicQos * topic_qos);

typedef struct DataReader {
    void * handle;
};

ReturnCode_t read(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t take(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t read_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, ReadCondition a_condition);
ReturnCode_t take_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, ReadCondition a_condition);
ReturnCode_t read_next_sample(DataReader * reader, Data data_values, SampleInfo sample_info);
ReturnCode_t take_next_sample(DataReader * reader, Data data_values, SampleInfo sample_info);
ReturnCode_t read_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t a_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t take_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t a_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t read_next_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t take_next_instance(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
ReturnCode_t read_next_instance_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, ReadCondition a_condition);
ReturnCode_t take_next_instance_w_condition(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos, long max_samples, InstanceHandle_t previous_handle, ReadCondition a_condition);
ReturnCode_t return_loan(DataReader * reader, DataSeq datas, SampleInfoSeq sample_infos);
ReturnCode_t get_key_value(DataReader * reader, Data key_holder, InstanceHandle_t handle);
instanceHandle_t lookup_instance(DataReader * reader, Data instance_data);
ReadCondition create_readcondition(DataReader * reader, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states);
QueryCondition create_querycondition(DataReader * reader, SampleStateMask sample_states, ViewStateMask view_states, InstanceStateMask instance_states, string query_expression, StringSeq query_parameters);
ReturnCode_t delete_readcondition(DataReader * reader, ReadCondition a_condition);
ReturnCode_t delete_contained_entities(DataReader * reader);
ReturnCode_t set_qos(DataReader * reader, DataReaderQos qos);
ReturnCode_t get_qos(DataReader * reader, DataReaderQos qos);
ReturnCode_t set_listener(DataReader * reader, DataReaderListener a_listener, StatusMask mask);
DataReaderListener get_listener(DataReader * reader);
TopicDescription get_topicdescription(DataReader * reader);
Subscriber get_subscriber(DataReader * reader);
ReturnCode_t get_sample_rejected_status(DataReader * reader, SampleRejectedStatus status);
ReturnCode_t get_liveliness_changed_status(DataReader * reader, LivelinessChangedStatus status);
ReturnCode_t get_requested_deadline_missed_status(DataReader * reader, RequestedDeadlineMissedStatus status);
ReturnCode_t get_requested_incompatible_qos_status(DataReader * reader, RequestedIncompatibleQosStatus status);
ReturnCode_t get_subscription_matched_status(DataReader * reader, SubscriptionMatchedStatus status);
ReturnCode_t get_sample_lost_status(DataReader * reader, SampleLostStatus status);
ReturnCode_t wait_for_historical_data(DataReader * reader, Duration_t max_wait);
ReturnCode_t get_matched_publications(DataReader * reader, InstanceHandleSeq publication_handles);
ReturnCode_t get_matched_publication_data(DataReader * reader, PublicationBuiltinTopicData publication_data, InstanceHandle_t publication_handle);
