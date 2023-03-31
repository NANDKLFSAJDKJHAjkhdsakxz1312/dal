#include "hmw_greenstonedds/utils/ConfigParse.h"

Locator_t ConfigParse::GetLocatorFromAddr(std::string& addr)
{
    std::string ip;
    uint32_t port;

    auto pos = addr.find(":");
    if (pos == addr.npos) {
        ip = addr;
        port = 0;
    }
    else {
        ip = addr.substr(0, pos);
        port = atoi(addr.substr(pos + 1).c_str());
    }

    return Locator_t(LOCATOR_KIND_UDPv4, port, (octet*)ip.c_str());
}

void ConfigParse::SetSecurityQos(ParticipantQosPtr qos)
{
    // Configurate Authentication
    qos->property_.value_.emplace_back("dds.sec.auth.plugin", "builtin.PKI-DH");
    qos->property_.value_.emplace_back("dds.sec.auth.identity_ca", "file:./certs/maincacert.pem");
    qos->property_.value_.emplace_back("dds.sec.auth.identity_certificate",
                                       "file:./certs/partcert.pem");
    qos->property_.value_.emplace_back("dds.sec.auth.private_key", "file:./certs/partkey.pem");
    qos->property_.value_.emplace_back("dds.sec.auth.password",
                                       "");  // password is ignored if private key is set

    // Configurate Access Control
    qos->property_.value_.emplace_back("dds.sec.access.plugin", "builtin.Access-Permissions");
    qos->property_.value_.emplace_back("dds.sec.access.permissions_ca",
                                       "file:./certs/maincacert.pem");
    qos->property_.value_.emplace_back("dds.sec.access.governance",
                                       "file:./certs/governance.smime");
    qos->property_.value_.emplace_back("dds.sec.access.permissions",
                                       "file:./certs/permissions.smime");

    // Configurate Cryptography
    qos->property_.value_.emplace_back("dds.sec.crypto.plugin", "builtin.AES-GCM_GMAC");
}

bool ConfigParse::LoadCfgFile(const std::string& cfg_path)
{
    std::ifstream jsonfile(cfg_path);
    try {
        jsonfile >> j;
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return false;
    }
    jsonfile.close();
    initialized = true;
    return true;
}

ParticipantQosPtr ConfigParse::GetParticipantQosFromJson(const char* participant_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    if (!(j.contains("domain_participant_qos"))) {
        std::cout << "domain_participant_qos not found in json file!" << std::endl;
        return nullptr;
    }

    if (!(j["domain_participant_qos"].contains(participant_cfg_name))) {
        std::cout << participant_cfg_name << " not found in domain_participant_qos in json file!"
                  << std::endl;
        return nullptr;
    }

    ParticipantQosPtr participant_qos = std::make_shared<dds::domain::DomainParticipantQos>();
    ParticipantAttributes participant_attr;

    participant_attr.spdpAttributes.domainId = 10;
    participant_attr.useBuiltinTransports = true;
    participant_attr.participantID = 10;
    participant_attr.heartbeatPeriod = 4;
    participant_attr.recvMode = RecvMode::AsyncRecvMode;
    participant_attr.shared_memory_size = 100 * 1024 * 1024;
    participant_attr.useWLP = false;

    auto j_sub = j["domain_participant_qos"][participant_cfg_name];

    if (j_sub.contains("domain_id")) {
        participant_attr.spdpAttributes.domainId = j_sub["domain_id"].get<uint32_t>();
    }

    if (j_sub.contains("local_host")) {
        std::string localhost = j_sub["local_host"].get<std::string>();
        participant_attr.spdpAttributes.metatrafficUnicastLocatorList.push_back(
            GetLocatorFromAddr(localhost));
    }

    if (j_sub.contains("remote_unicast_list")) {
        for (std::string remote_unicast_addr : j_sub["remote_unicast_list"]) {
            participant_attr.spdpAttributes.defaultRemoteUnicastLocatorList.push_back(
                GetLocatorFromAddr(remote_unicast_addr));
        }
    }

    if (j_sub.contains("unicast_list")) {
        for (std::string unicast_addr : j_sub["unicast_list"]) {
            participant_attr.spdpAttributes.metatrafficUnicastLocatorList.push_back(
                GetLocatorFromAddr(unicast_addr));
        }
    }

    if (j_sub.contains("multicast_list")) {
        for (std::string multicast_addr : j_sub["multicast_list"]) {
            participant_attr.spdpAttributes.metatrafficMulticastLocatorList.push_back(
                GetLocatorFromAddr(multicast_addr));
        }
    }

    if (j_sub.contains("participant_id")) {
        participant_attr.participantID = j_sub["participant_id"].get<uint32_t>();
    }

    if (j_sub.contains("heartbeat_period")) {
        participant_attr.heartbeatPeriod = j_sub["heartbeat_period"].get<uint32_t>();
    }

    if (j_sub.contains("recv_sync")) {
        bool recv_mode = j_sub["recv_sync"].get<bool>();
        if (recv_mode)
            participant_attr.recvMode = RecvMode::SynchRecvMode;
        else
            participant_attr.recvMode = RecvMode::AsyncRecvMode;
    }

    if (j_sub.contains("shared_memory_size")) {
        participant_attr.shared_memory_size = j_sub["shared_memory_size"].get<uint32_t>();
    }

    if (j_sub.contains("useWLP")) {
        participant_attr.useWLP = j_sub["useWLP"].get<bool>();
    }

    if (j_sub.contains("user_data")) {
        std::string str = j_sub["user_data"].get<std::string>();
        for (auto e : str) {
            participant_qos->user_data.value.push_back(e);
        }
    }

    if (j_sub.contains("enable_security") && j_sub["enable_security"].get<bool>()) {
        SetSecurityQos(participant_qos);
    }

    participant_qos->rtps_participant_attributes = participant_attr;

    return participant_qos;
}

dds::domain::DomainParticipant_ptr
ConfigParse::GetParticipantFromJson(const char* participant_cfg_name,
                                    dds::domain::DomainParticipantListener* listener,
                                    DDS::StatusMask mask)
{
    ParticipantQosPtr participant_qos = GetParticipantQosFromJson(participant_cfg_name);
    dds::domain::DomainParticipant_ptr dp_ptr =
        dds::domain::DomainParticipantFactory::get_instance()->create_participant(
            participant_qos->rtps_participant_attributes.spdpAttributes.domainId,
            *participant_qos,
            listener,
            mask);
    return dp_ptr;
}

PublisherQosPtr ConfigParse::GetPubQosFromJson(const char* publisher_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    PublisherQosPtr pub_qos = std::make_shared<dds::pub::PublisherQos>();
    if (j.contains("publisher_qos") && j["publisher_qos"].contains(publisher_cfg_name)) {
        auto j_sub = j["publisher_qos"][publisher_cfg_name];
        if (j_sub.contains("group_data")) {
            std::string str = j_sub["group_data"].get<std::string>();
            for (auto e : str) {
                pub_qos->group_data.value.push_back(e);
            }
        }
    }

    return pub_qos;
}

dds::pub::Publisher_ptr ConfigParse::GetPubFromJson(const char* publisher_cfg_name,
                                                    dds::domain::DomainParticipant_ptr dp,
                                                    dds::pub::PublisherListener* listener,
                                                    DDS::StatusMask mask)
{
    PublisherQosPtr pub_qos = GetPubQosFromJson(publisher_cfg_name);
    dds::pub::Publisher_ptr pub_ptr = dp->create_publisher(*pub_qos, listener, mask);
    return pub_ptr;
}

SubscriberQosPtr ConfigParse::GetSubQosFromJson(const char* subscriber_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    SubscriberQosPtr sub_qos = std::make_shared<dds::sub::SubscriberQos>();
    if (j.contains("subscriber_qos") && j["subscriber_qos"].contains(subscriber_cfg_name)) {
        auto j_sub = j["subscriber_qos"][subscriber_cfg_name];
        if (j_sub.contains("group_data")) {
            std::string str = j_sub["group_data"].get<std::string>();
            for (auto e : str) {
                sub_qos->group_data.value.push_back(e);
            }
        }
    }

    return sub_qos;
}

dds::sub::Subscriber_ptr ConfigParse::GetSubFromJson(const char* subscriber_cfg_name,
                                                     dds::domain::DomainParticipant_ptr dp,
                                                     dds::sub::SubscriberListener* listener,
                                                     DDS::StatusMask mask)
{
    SubscriberQosPtr sub_qos = GetSubQosFromJson(subscriber_cfg_name);
    dds::sub::Subscriber_ptr sub_ptr = dp->create_subscriber(*sub_qos, listener, mask);
    return sub_ptr;
}

WriterQosPtr ConfigParse::GetWriterQosFromJson(const char* writer_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    if (!(j.contains("writer_qos"))) {
        std::cout << "writer_qos not found in json file!" << std::endl;
        return nullptr;
    }

    if (!(j["writer_qos"].contains(writer_cfg_name))) {
        std::cout << writer_cfg_name << " not found in writer_qos in json file!" << std::endl;
        return nullptr;
    }

    WriterQosPtr writer_qos = std::make_shared<dds::pub::DataWriterQos>();
    dds::pub::DataWriterAttributes datawriter_attr;

    writer_qos->resource_limits.max_samples = 50;
    writer_qos->resource_limits.max_instances = 1;
    writer_qos->resource_limits.max_samples_per_instance = 50;
    writer_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
    writer_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
    writer_qos->history.depth = 1;
    writer_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
    writer_qos->reliability.max_blocking_time = Duration_t(100);
    writer_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
    writer_qos->ownership_strength.value = 0;
    writer_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
    // writer_qos->liveliness.lease_duration = Duration().duration_infinite();
    // writer_qos->deadline.period = Duration().duration_infinite();
    // writer_qos->life_span.duration = Duration().duration_zero();

    datawriter_attr.isStateful = true;
    datawriter_attr.pushMode = true;
    datawriter_attr.isSync = false;
    datawriter_attr.commKind = 1;
    datawriter_attr.isAutoOp = true;
    datawriter_attr.heartbeatPeriod = 4;
    datawriter_attr.nackResponseDelay = 1;
    datawriter_attr.nackSupperRessionDuration = 1;
    datawriter_attr.historyCacheCapacity = 100;
    datawriter_attr.maxFragSize = 65500;
    datawriter_attr.dataChannelFlowCtlBandWidth = 0;
    datawriter_attr.hbWithDataPerSeqNum = 10;
    datawriter_attr.batchSize = 10;
    datawriter_attr.enableZeroCopy = false;
    datawriter_attr.zeroCopyMemorySize = 104857600;

    auto j_sub = j["writer_qos"][writer_cfg_name];

    if (j_sub.contains("resource_limits")) {
        if (j_sub["resource_limits"].contains("max_samples"))
            writer_qos->resource_limits.max_samples =
                j_sub["resource_limits"]["max_samples"].get<uint32_t>();
        if (j_sub["resource_limits"].contains("max_instances"))
            writer_qos->resource_limits.max_instances =
                j_sub["resource_limits"]["max_instances"].get<uint32_t>();
        if (j_sub["resource_limits"].contains("max_samples_per_instance"))
            writer_qos->resource_limits.max_samples_per_instance =
                j_sub["resource_limits"]["max_samples_per_instance"].get<uint32_t>();
    }

    if (j_sub.contains("durability")) {
        if (j_sub["durability"].contains("kind")) {
            std::string durability = j_sub["durability"]["kind"].get<std::string>();
            if (durability == "VOLATILE_DURABILITY_QOS") {
                writer_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
            }
            else if (durability == "TRANSIENT_LOCAL_DURABILITY_QOS") {
                writer_qos->durability.kind =
                    DurabilityQosPolicyKind::TRANSIENT_LOCAL_DURABILITY_QOS;
            }
            else {
                std::cout << "Please configure a valid DURABILITY Kind QoS" << std::endl;
                return nullptr;
            }
        }
    }

    if (j_sub.contains("history")) {
        if (j_sub["history"].contains("kind")) {
            std::string history = j_sub["history"]["kind"].get<std::string>();
            if (history == "KEEP_LAST_HISTORY_QOS") {
                writer_qos->history.kind = HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
            }
            else if (history == "KEEP_ALL_HISTORY_QOS") {
                writer_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
            }
            else {
                std::cout << "Please configure a valid HISTORY Kind QoS" << std::endl;
                return nullptr;
            }
        }
        if (j_sub["history"].contains("depth"))
            writer_qos->history.depth = j_sub["history"]["depth"].get<uint32_t>();
    }

    if (j_sub.contains("reliability")) {
        if (j_sub["reliability"].contains("kind")) {
            std::string reliability = j_sub["reliability"]["kind"].get<std::string>();
            if (reliability == "RELIABLE_RELIABILITY_QOS") {
                writer_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
            }
            else if (reliability == "BEST_EFFORT_RELIABILITY_QOS") {
                writer_qos->reliability.kind =
                    ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
            }
            else {
                std::cout << "Please configure a valid RELIABILITY Kind QoS" << std::endl;
                return nullptr;
            }
        }
        if (j_sub["reliability"].contains("max_blocking_time")) {
            uint32_t max_blocking_time = j_sub["reliability"]["max_blocking_time"].get<uint32_t>();
            writer_qos->reliability.max_blocking_time = Duration_t(max_blocking_time);
        }
    }

    if (j_sub.contains("ownership")) {
        if (j_sub["ownership"].contains("kind")) {
            std::string ownership = j_sub["ownership"]["kind"].get<std::string>();
            if (ownership == "SHARED_OWNERSHIP_QOS") {
                writer_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
            }
            else if (ownership == "EXCLUSIVE_OWNERSHIP_QOS") {
                writer_qos->ownership.kind = OwnershipQosPolicyKind::EXCLUSIVE_OWNERSHIP_QOS;
            }
            else {
                std::cout << "Please configure a valid OWNERSHIP Kind QoS" << std::endl;
                return nullptr;
            }
        }
    }

    if (j_sub.contains("ownership_strength")) {
        if (j_sub["ownership_strength"].contains("value"))
            writer_qos->ownership_strength.value =
                j_sub["ownership_strength"]["value"].get<uint32_t>();
    }

    if (j_sub.contains("liveliness")) {
        if (j_sub["liveliness"].contains("kind")) {
            std::string liveliness = j_sub["liveliness"]["kind"].get<std::string>();
            if (liveliness == "AUTOMATIC_LIVELINESS_QOS") {
                writer_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
            }
            else if (liveliness == "MANUAL_BY_PARTICIPANT_LIVELINESS_QOS") {
                writer_qos->liveliness.kind =
                    LivelinessQosPolicyKind::MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            }
            else if (liveliness == "MANUAL_BY_TOPIC_LIVELINESS_QOS") {
                writer_qos->liveliness.kind =
                    LivelinessQosPolicyKind::MANUAL_BY_TOPIC_LIVELINESS_QOS;
            }
            else {
                std::cout << "Please configure a valid LIVELINESS Kind QoS" << std::endl;
                return nullptr;
            }
        }
        if (j_sub["liveliness"].contains("lease_duration")) {
            uint32_t duration = j_sub["liveliness"]["lease_duration"].get<uint32_t>();
            writer_qos->liveliness.lease_duration = Duration_t(duration);
        }
    }

    if (j_sub.contains("deadline")) {
        if (j_sub["deadline"].contains("period")) {
            uint32_t period = j_sub["deadline"]["period"].get<uint32_t>();
            writer_qos->deadline.period = Duration_t(period);
        }
    }

    if (j_sub.contains("lifespan")) {
        if (j_sub["lifespan"].contains("duration")) {
            uint32_t duration = j_sub["lifespan"]["duration"].get<uint32_t>();
            writer_qos->life_span.duration = Duration_t(duration);
        }
    }

    if (j_sub.contains("user_data")) {
        std::string str = j_sub["user_data"].get<std::string>();
        for (auto e : str) {
            writer_qos->user_data.value.push_back(e);
        }
    }

    if (j_sub.contains("attributes")) {
        auto attributes = j_sub["attributes"];
        if (attributes.contains("stateful"))
            datawriter_attr.isStateful = attributes["stateful"].get<bool>();
        if (attributes.contains("push_mode"))
            datawriter_attr.pushMode = attributes["push_mode"].get<bool>();
        if (attributes.contains("sync"))
            datawriter_attr.isSync = attributes["sync"].get<bool>();
        if (attributes.contains("comm_kind"))
            datawriter_attr.commKind = attributes["comm_kind"].get<uint32_t>();
        if (attributes.contains("auto_op"))
            datawriter_attr.isAutoOp = attributes["auto_op"].get<bool>();
        if (attributes.contains("heartbeat_period"))
            datawriter_attr.heartbeatPeriod = attributes["heartbeat_period"].get<uint32_t>();
        if (attributes.contains("nack_response_delay"))
            datawriter_attr.nackResponseDelay = attributes["nack_response_delay"].get<uint32_t>();
        if (attributes.contains("nack_suppression_duration"))
            datawriter_attr.nackSupperRessionDuration =
                attributes["nack_suppression_duration"].get<uint32_t>();
        if (attributes.contains("history_cache_capacity"))
            datawriter_attr.historyCacheCapacity =
                attributes["history_cache_capacity"].get<uint32_t>();
        if (attributes.contains("max_frag_size"))
            datawriter_attr.maxFragSize = attributes["max_frag_size"].get<uint32_t>();
        if (attributes.contains("channel_flow_ctrl"))
            datawriter_attr.dataChannelFlowCtlBandWidth =
                attributes["channel_flow_ctrl"].get<uint32_t>();
        if (attributes.contains("hbWithDataPerSeqNum"))
            datawriter_attr.hbWithDataPerSeqNum = attributes["hbWithDataPerSeqNum"].get<uint32_t>();
        if (attributes.contains("batchSize"))
            datawriter_attr.batchSize = attributes["batchSize"].get<uint32_t>();
        if (attributes.contains("enableZeroCopy"))
            datawriter_attr.enableZeroCopy = attributes["enableZeroCopy"].get<bool>();
        if (attributes.contains("zeroCopyMemorySize"))
            datawriter_attr.zeroCopyMemorySize = attributes["zeroCopyMemorySize"].get<uint32_t>();
    }

    writer_qos->attributes = datawriter_attr;

    return writer_qos;
}

dds::pub::DataWriter_ptr ConfigParse::GetWriterFromJson(const char* writer_cfg_name,
                                                        dds::pub::Publisher_ptr pub,
                                                        dds::topic::Topic_ptr topic,
                                                        dds::pub::DataWriterListener* listener,
                                                        DDS::StatusMask mask)
{
    WriterQosPtr writer_qos = GetWriterQosFromJson(writer_cfg_name);
    dds::pub::DataWriter_ptr writer_ptr =
        pub->create_datawriter(topic, *writer_qos, listener, mask);
    return writer_ptr;
}

ReaderQosPtr ConfigParse::GetReaderQosFromJson(const char* reader_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    if (!(j.contains("reader_qos"))) {
        std::cout << "reader_qos not found in json file!" << std::endl;
        return nullptr;
    }

    if (!(j["reader_qos"].contains(reader_cfg_name))) {
        std::cout << reader_cfg_name << " not found in reader_qos in json file!" << std::endl;
        return nullptr;
    }

    ReaderQosPtr reader_qos = std::make_shared<dds::sub::DataReaderQos>();
    dds::sub::DataReaderAttributes datareader_attr;

    reader_qos->resource_limits.max_samples = 50;
    reader_qos->resource_limits.max_instances = 1;
    reader_qos->resource_limits.max_samples_per_instance = 50;
    reader_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
    reader_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
    reader_qos->history.depth = 1;
    reader_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
    reader_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
    reader_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
    // reader_qos->liveliness.lease_duration = Duration().duration_infinite();
    // reader_qos->deadline.period = Duration().duration_infinite();

    datareader_attr.commKind = 1;
    datareader_attr.isAutoOp = true;
    datareader_attr.heartbeatResponseDelay = 1;
    datareader_attr.heartbeatSuppressionDuration = 1;
    datareader_attr.ackWitchDataPerSeqNum = 10;

    auto j_sub = j["reader_qos"][reader_cfg_name];

    if (j_sub.contains("resource_limits")) {
        if (j_sub["resource_limits"].contains("max_samples"))
            reader_qos->resource_limits.max_samples =
                j_sub["resource_limits"]["max_samples"].get<uint32_t>();
        if (j_sub["resource_limits"].contains("max_instances"))
            reader_qos->resource_limits.max_instances =
                j_sub["resource_limits"]["max_instances"].get<uint32_t>();
        if (j_sub["resource_limits"].contains("max_samples_per_instance"))
            reader_qos->resource_limits.max_samples_per_instance =
                j_sub["resource_limits"]["max_samples_per_instance"].get<uint32_t>();
    }

    if (j_sub.contains("durability")) {
        if (j_sub["durability"].contains("kind")) {
            std::string durability = j_sub["durability"]["kind"].get<std::string>();
            if (durability == "VOLATILE_DURABILITY_QOS") {
                reader_qos->durability.kind = DurabilityQosPolicyKind::VOLATILE_DURABILITY_QOS;
            }
            else if (durability == "TRANSIENT_LOCAL_DURABILITY_QOS") {
                reader_qos->durability.kind =
                    DurabilityQosPolicyKind::TRANSIENT_LOCAL_DURABILITY_QOS;
            }
            else {
                std::cout << "Please configure a valid DURABILITY Kind QoS" << std::endl;
                return nullptr;
            }
        }
    }

    if (j_sub.contains("history")) {
        if (j_sub["history"].contains("kind")) {
            std::string history = j_sub["history"]["kind"].get<std::string>();
            if (history == "KEEP_LAST_HISTORY_QOS") {
                reader_qos->history.kind = HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
            }
            else if (history == "KEEP_ALL_HISTORY_QOS") {
                reader_qos->history.kind = HistoryQosPolicyKind::KEEP_ALL_HISTORY_QOS;
            }
            else {
                std::cout << "Please configure a valid HISTORY Kind QoS" << std::endl;
                return nullptr;
            }
        }
        if (j_sub["history"].contains("depth"))
            reader_qos->history.depth = j_sub["history"]["depth"].get<uint32_t>();
    }

    if (j_sub.contains("reliability")) {
        if (j_sub["reliability"].contains("kind")) {
            std::string reliability = j_sub["reliability"]["kind"].get<std::string>();
            if (reliability == "RELIABLE_RELIABILITY_QOS") {
                reader_qos->reliability.kind = ReliabilityQosPolicyKind::RELIABLE_RELIABILITY_QOS;
            }
            else if (reliability == "BEST_EFFORT_RELIABILITY_QOS") {
                reader_qos->reliability.kind =
                    ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
            }
            else {
                std::cout << "Please configure a valid RELIABILITY Kind QoS" << std::endl;
                return nullptr;
            }
        }
    }

    if (j_sub.contains("ownership")) {
        if (j_sub["ownership"].contains("kind")) {
            std::string ownership = j_sub["ownership"]["kind"].get<std::string>();
            if (ownership == "SHARED_OWNERSHIP_QOS") {
                reader_qos->ownership.kind = OwnershipQosPolicyKind::SHARED_OWNERSHIP_QOS;
            }
            else if (ownership == "EXCLUSIVE_OWNERSHIP_QOS") {
                reader_qos->ownership.kind = OwnershipQosPolicyKind::EXCLUSIVE_OWNERSHIP_QOS;
            }
            else {
                std::cout << "Please configure a valid OWNERSHIP Kind QoS" << std::endl;
                return nullptr;
            }
        }
    }

    if (j_sub.contains("liveliness")) {
        if (j_sub["liveliness"].contains("kind")) {
            std::string liveliness = j_sub["liveliness"]["kind"].get<std::string>();
            if (liveliness == "AUTOMATIC_LIVELINESS_QOS") {
                reader_qos->liveliness.kind = LivelinessQosPolicyKind::AUTOMATIC_LIVELINESS_QOS;
            }
            else if (liveliness == "MANUAL_BY_PARTICIPANT_LIVELINESS_QOS") {
                reader_qos->liveliness.kind =
                    LivelinessQosPolicyKind::MANUAL_BY_PARTICIPANT_LIVELINESS_QOS;
            }
            else if (liveliness == "MANUAL_BY_TOPIC_LIVELINESS_QOS") {
                reader_qos->liveliness.kind =
                    LivelinessQosPolicyKind::MANUAL_BY_TOPIC_LIVELINESS_QOS;
            }
            else {
                std::cout << "Please configure a valid LIVELINESS Kind QoS" << std::endl;
                return nullptr;
            }
        }
        if (j_sub["liveliness"].contains("lease_duration")) {
            uint32_t duration = j_sub["liveliness"]["lease_duration"].get<uint32_t>();
            reader_qos->liveliness.lease_duration = Duration_t(duration);
        }
    }

    if (j_sub.contains("deadline")) {
        if (j_sub["deadline"].contains("period")) {
            uint32_t period = j_sub["deadline"]["period"].get<uint32_t>();
            reader_qos->deadline.period = Duration_t(period);
        }
    }

    if (j_sub.contains("user_data")) {
        std::string str = j_sub["user_data"].get<std::string>();
        for (auto e : str) {
            reader_qos->user_data.value.push_back(e);
        }
    }

    if (j_sub.contains("attributes")) {
        auto attributes = j_sub["attributes"];
        if (attributes.contains("comm_kind"))
            datareader_attr.commKind = attributes["comm_kind"].get<uint32_t>();
        if (attributes.contains("auto_op")) {
            datareader_attr.isAutoOp = attributes["auto_op"].get<bool>();
        }
        if (attributes.contains("heartbeat_response_delay"))
            datareader_attr.heartbeatResponseDelay =
                attributes["heartbeat_response_delay"].get<uint32_t>();
        if (attributes.contains("heartbeat_suppression_duration"))
            datareader_attr.heartbeatSuppressionDuration =
                attributes["heartbeat_suppression_duration"].get<uint32_t>();
        if (attributes.contains("ack_which_data_per_seq_num"))
            datareader_attr.ackWitchDataPerSeqNum =
                attributes["ack_which_data_per_seq_num"].get<uint32_t>();
    }

    reader_qos->attributes = datareader_attr;
    return reader_qos;
}

dds::sub::DataReader_ptr ConfigParse::GetReaderFromJson(const char* reader_cfg_name,
                                                        dds::sub::Subscriber_ptr sub,
                                                        dds::topic::Topic_ptr topic,
                                                        dds::sub::DataReaderListener* listener,
                                                        DDS::StatusMask mask)
{
    ReaderQosPtr reader_qos = GetReaderQosFromJson(reader_cfg_name);
    dds::sub::DataReader_ptr reader_ptr =
        sub->create_datareader(topic, *reader_qos, listener, mask);
    return reader_ptr;
}

TopicQosPtr ConfigParse::GetTopicQosFromJson(const char* topic_cfg_name)
{
    if (!initialized) {
        std::cout << "Please run LoadCfgFile() for initialization first!" << std::endl;
        return nullptr;
    }

    TopicQosPtr topic_qos = std::make_shared<dds::topic::TopicQos>();
    if (j.contains("topic_qos") && j["topic_qos"].contains(topic_cfg_name)) {
        auto j_sub = j["topic_qos"][topic_cfg_name];
        if (j_sub.contains("topic_data")) {
            std::string str = j_sub["topic_data"].get<std::string>();
            for (auto e : str) {
                topic_qos->topic_data.value.push_back(e);
            }
        }
    }

    return topic_qos;
}

dds::topic::Topic_ptr ConfigParse::GetTopicFromJson(const char* topic_cfg_name,
                                                    dds::domain::DomainParticipant_ptr dp,
                                                    std::string& topic_name,
                                                    std::string& topic_type_name,
                                                    dds::topic::TopicListener* listener,
                                                    DDS::StatusMask mask)
{
    TopicQosPtr topic_qos = GetTopicQosFromJson(topic_cfg_name);
    dds::topic::Topic_ptr topic_ptr =
        dp->create_topic(topic_name, topic_type_name, *topic_qos, listener, mask);
    return topic_ptr;
}