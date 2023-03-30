/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 *Desc:
 *Desc:
 */

#ifndef __GSTONE_QOSPOLICY_API_H
#define __GSTONE_QOSPOLICY_API_H

#include <string>
#include <vector>
#include "rtps/Duration.h"
#include "gs_dds_def.h"
#include "rtps/DdsCdr.h"

const std::string USERDATA_QOS_POLICY_NAME = "UserData";
const std::string DURABILITY_QOS_POLICY_NAME = "Durability";
const std::string PRESENTATION_QOS_POLICY_NAME = "Presentation";
const std::string DEADLINE_QOS_POLICY_NAME = "Deadline";
const std::string LATENCYBUDGET_QOS_POLICY_NAME = "LatencyBudget";
const std::string OWNERSHIP_QOS_POLICY_NAME = "Ownership";
const std::string OWNERSHIPSTRENGTH_QOS_POLICY_NAME = "OwnershipStrength";
const std::string LIVELINESS_QOS_POLICY_NAME = "Liveliness";
const std::string TIMEBASEDFILTER_QOS_POLICY_NAME = "TimeBasedFilter";
const std::string PARTITION_QOS_POLICY_NAME = "Partition";
const std::string RELIABILITY_QOS_POLICY_NAME = "Reliability";
const std::string DESTINATIONORDER_QOS_POLICY_NAME = "DestinationOrder";
const std::string HISTORY_QOS_POLICY_NAME = "History";
const std::string RESOURCELIMITS_QOS_POLICY_NAME = "ResourceLimits";
const std::string ENTITYFACTORY_QOS_POLICY_NAME = "EntityFactory";
const std::string WRITERDATALIFECYCLE_QOS_POLICY_NAME = "WriterDataLifecycle";
const std::string READERDATALIFECYCLE_QOS_POLICY_NAME = "ReaderDataLifecycle";
const std::string TOPICDATA_QOS_POLICY_NAME = "TopicData";
const std::string GROUPDATA_QOS_POLICY_NAME = "GroupData";
const std::string TRANSPORTPRIORITY_QOS_POLICY_NAME = "TransportPriority";
const std::string LIFESPAN_QOS_POLICY_NAME = "Lifespan";
const std::string DURABILITYSERVICE_POLICY_NAME = "DurabilityService";

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API QosPolicy
{
public:
    QosPolicy() = delete;
    QosPolicy(std::string QosName) : name(QosName) {}

    std::string name;
};

typedef int QosPolicyId_t;
typedef int QosPolicyLong_t;

const QosPolicyId_t INVALID_QOS_POLICY_ID = 0;
const QosPolicyId_t USERDATA_QOS_POLICY_ID = 1;
const QosPolicyId_t DURABILITY_QOS_POLICY_ID = 2;
const QosPolicyId_t PRESENTATION_QOS_POLICY_ID = 3;
const QosPolicyId_t DEADLINE_QOS_POLICY_ID = 4;
const QosPolicyId_t LATENCYBUDGET_QOS_POLICY_ID = 5;
const QosPolicyId_t OWNERSHIP_QOS_POLICY_ID = 6;
const QosPolicyId_t OWNERSHIPSTRENGTH_QOS_POLICY_ID = 7;
const QosPolicyId_t LIVELINESS_QOS_POLICY_ID = 8;
const QosPolicyId_t TIMEBASEDFILTER_QOS_POLICY_ID = 9;
const QosPolicyId_t PARTITION_QOS_POLICY_ID = 10;
const QosPolicyId_t RELIABILITY_QOS_POLICY_ID = 11;
const QosPolicyId_t DESTINATIONORDER_QOS_POLICY_ID = 12;
const QosPolicyId_t HISTORY_QOS_POLICY_ID = 13;
const QosPolicyId_t RESOURCELIMITS_QOS_POLICY_ID = 14;
const QosPolicyId_t ENTITYFACTORY_QOS_POLICY_ID = 15;
const QosPolicyId_t WRITERDATALIFECYCLE_QOS_POLICY_ID = 16;
const QosPolicyId_t READERDATALIFECYCLE_QOS_POLICY_ID = 17;
const QosPolicyId_t TOPICDATA_QOS_POLICY_ID = 18;
const QosPolicyId_t GROUPDATA_QOS_POLICY_ID = 19;
const QosPolicyId_t TRANSPORTPRIORITY_QOS_POLICY_ID = 20;
const QosPolicyId_t LIFESPAN_QOS_POLICY_ID = 21;
const QosPolicyId_t DURABILITYSERVICE_QOS_POLICY_ID = 22;

// const Duration_t INFINITE(0x7fffffff,0xffffffff);
const INT32_T LENGTH_UNLIMITED = 0;

class GS_DDS4CPP_API UserDataQosPolicy : public QosPolicy
{
public:
    UserDataQosPolicy() : QosPolicy(USERDATA_QOS_POLICY_NAME), value() {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(value);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(value);
        return cdr;
    }

    std::vector<octet> value;
};

class GS_DDS4CPP_API TopicDataQosPolicy : public QosPolicy
{
public:
    TopicDataQosPolicy() : QosPolicy(TOPICDATA_QOS_POLICY_NAME), value() {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(value);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(value);
        return cdr;
    }

    std::vector<octet> value;
};

class GS_DDS4CPP_API GroupDataQosPolicy : public QosPolicy
{
public:
    GroupDataQosPolicy() : QosPolicy(GROUPDATA_QOS_POLICY_NAME), value() {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(value);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(value);
        return cdr;
    }

    std::vector<octet> value;
};

class GS_DDS4CPP_API PartitionQosPolicy : public QosPolicy
{
public:
    PartitionQosPolicy() : QosPolicy(PARTITION_QOS_POLICY_NAME), value() {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(value);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(value);
        return cdr;
    }

    std::vector<std::string> value;
};

class GS_DDS4CPP_API TransportPriorityQosPolicy : public QosPolicy
{
public:
    TransportPriorityQosPolicy() : QosPolicy(TRANSPORTPRIORITY_QOS_POLICY_NAME), value(0) {}

public:
    QosPolicyLong_t value;
};

class GS_DDS4CPP_API LifespanQosPolicy : public QosPolicy
{
public:
    LifespanQosPolicy() : QosPolicy(LIVELINESS_QOS_POLICY_NAME), duration(Duration_t::duration_infinite()) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(duration.seconds);
        cdr.serialize(duration.fraction);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(duration.seconds);
        cdr.deserialize(duration.fraction);
        return cdr;
    }

public:
    Duration_t duration;
};

enum DurabilityQosPolicyKind
{
    VOLATILE_DURABILITY_QOS = 0x00,
    TRANSIENT_LOCAL_DURABILITY_QOS,
    TRANSIENT_DURABILITY_QOS,
    PERSISTENT_DURABILITY_QOS
};

class GS_DDS4CPP_API DurabilityQosPolicy : public QosPolicy
{
public:
    DurabilityQosPolicy() : QosPolicy(DURABILITY_QOS_POLICY_NAME), kind(VOLATILE_DURABILITY_QOS) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(kind);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(kind);
        return cdr;
    }

public:
    DurabilityQosPolicyKind kind;
};

enum PresentationQosPolicyAccessScopeKind
{
    INSTANCE_PRESENTATION_QOS = 0x00,
    TOPIC_PRESENTATION_QOS,
    GROUP_PRESENTATION_QOS
};

class GS_DDS4CPP_API PresentationQosPolicy : public QosPolicy
{
public:
    PresentationQosPolicy()
        : QosPolicy(PRESENTATION_QOS_POLICY_NAME),
          access_scope(INSTANCE_PRESENTATION_QOS),
          coherent_access(false),
          ordered_access(false)
    {
    }

public:
    PresentationQosPolicyAccessScopeKind access_scope;
    bool coherent_access;
    bool ordered_access;
};

class GS_DDS4CPP_API DeadlineQosPolicy : public QosPolicy
{
public:
    DeadlineQosPolicy() : QosPolicy(DEADLINE_QOS_POLICY_NAME), period(Duration_t::duration_infinite()) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(period.seconds);
        cdr.serialize(period.fraction);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(period.seconds);
        cdr.deserialize(period.fraction);
        return cdr;
    }

public:
    Duration_t period;
};

class GS_DDS4CPP_API LatencyBudgetQosPolicy : public QosPolicy
{
public:
    LatencyBudgetQosPolicy() : QosPolicy(LATENCYBUDGET_QOS_POLICY_NAME), duration(Duration_t::duration_zero()) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(duration.seconds);
        cdr.serialize(duration.fraction);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(duration.seconds);
        cdr.deserialize(duration.fraction);
        return cdr;
    }

public:
    Duration_t duration;
};

enum OwnershipQosPolicyKind
{
    SHARED_OWNERSHIP_QOS = 0x00,
    EXCLUSIVE_OWNERSHIP_QOS
};

class GS_DDS4CPP_API OwnershipQosPolicy : public QosPolicy
{
public:
    OwnershipQosPolicy() : QosPolicy(OWNERSHIP_QOS_POLICY_NAME), kind(SHARED_OWNERSHIP_QOS) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(kind);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(kind);
        return cdr;
    }

public:
    OwnershipQosPolicyKind kind;
};

class GS_DDS4CPP_API OwnershipStrengthQosPolicy : public QosPolicy
{
public:
    OwnershipStrengthQosPolicy() : QosPolicy(OWNERSHIPSTRENGTH_QOS_POLICY_NAME), value(0) {}

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(value);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(value);
        return cdr;
    }

public:
    QosPolicyLong_t value;
};

enum LivelinessQosPolicyKind
{
    AUTOMATIC_LIVELINESS_QOS = 0x00,
    MANUAL_BY_PARTICIPANT_LIVELINESS_QOS,
    MANUAL_BY_TOPIC_LIVELINESS_QOS
};
class GS_DDS4CPP_API LivelinessQosPolicy : public QosPolicy
{
public:
    LivelinessQosPolicy()
        : QosPolicy(LIVELINESS_QOS_POLICY_NAME),
          kind(AUTOMATIC_LIVELINESS_QOS),
          lease_duration(Duration_t::duration_infinite())
    {
    }

public:
    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(kind);
        cdr.serialize(lease_duration.seconds);
        cdr.serialize(lease_duration.fraction);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(kind);
        cdr.deserialize(lease_duration.seconds);
        cdr.deserialize(lease_duration.fraction);
        return cdr;
    }
    LivelinessQosPolicyKind kind;
    Duration_t lease_duration;
};

class GS_DDS4CPP_API TimeBasedFilterQosPolicy : public QosPolicy
{
public:
    TimeBasedFilterQosPolicy()
        : QosPolicy(TIMEBASEDFILTER_QOS_POLICY_NAME), minimum_separation(Duration::duration_zero())
    {
    }

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(minimum_separation.seconds);
        cdr.serialize(minimum_separation.fraction);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(minimum_separation.seconds);
        cdr.deserialize(minimum_separation.fraction);
        return cdr;
    }

    Duration_t minimum_separation;
};

enum ReliabilityQosPolicyKind
{
    BEST_EFFORT_RELIABILITY_QOS = 0x00,
    RELIABLE_RELIABILITY_QOS
};

class GS_DDS4CPP_API ReliabilityQosPolicy : public QosPolicy
{
public:
    ReliabilityQosPolicy()
        : QosPolicy(RELIABILITY_QOS_POLICY_NAME), kind(BEST_EFFORT_RELIABILITY_QOS), max_blocking_time(100)
    {
    }

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(kind);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(kind);
        return cdr;
    }

public:
    ReliabilityQosPolicyKind kind;
    Duration_t max_blocking_time;
};

enum DestinationOrderQosPolicyKind
{
    BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS = 0x00,
    BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS
};

class GS_DDS4CPP_API DestinationOrderQosPolicy : public QosPolicy
{
public:
    DestinationOrderQosPolicy()
        : QosPolicy(DESTINATIONORDER_QOS_POLICY_NAME), kind(BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS)
    {
    }

    DdsCdr &serialize(DdsCdr &cdr) const
    {
        cdr.serialize(kind);
        return cdr;
    }

    DdsCdr &deserialize(DdsCdr &cdr)
    {
        cdr.deserialize(kind);
        return cdr;
    }

public:
    DestinationOrderQosPolicyKind kind;
};

enum HistoryQosPolicyKind
{
    KEEP_LAST_HISTORY_QOS = 0x00,
    KEEP_ALL_HISTORY_QOS
};

class GS_DDS4CPP_API HistoryQosPolicy : public QosPolicy
{
public:
    HistoryQosPolicy() : QosPolicy(HISTORY_QOS_POLICY_NAME), kind(KEEP_LAST_HISTORY_QOS), depth(1) {}
    HistoryQosPolicyKind kind;
    QosPolicyLong_t depth;
};

class GS_DDS4CPP_API ResourceLimitsQosPolicy : public QosPolicy
{
public:
    ResourceLimitsQosPolicy()
        : QosPolicy(RESOURCELIMITS_QOS_POLICY_NAME),
          max_samples(LENGTH_UNLIMITED),
          max_instances(LENGTH_UNLIMITED),
          max_samples_per_instance(LENGTH_UNLIMITED)
    {
    }
    QosPolicyLong_t max_samples;
    QosPolicyLong_t max_instances;
    QosPolicyLong_t max_samples_per_instance;
};

class GS_DDS4CPP_API EntityFactoryQosPolicy : public QosPolicy
{
public:
    EntityFactoryQosPolicy() : QosPolicy(ENTITYFACTORY_QOS_POLICY_NAME), autoenable_created_entities(true) {}

    bool autoenable_created_entities;
};

class GS_DDS4CPP_API WriterDataLifecycleQosPolicy : public QosPolicy
{
public:
    WriterDataLifecycleQosPolicy()
        : QosPolicy(WRITERDATALIFECYCLE_QOS_POLICY_NAME), autodispose_unregistered_instances(true)
    {
    }
    bool autodispose_unregistered_instances;
};

class GS_DDS4CPP_API ReaderDataLifecycleQosPolicy : public QosPolicy
{
public:
    ReaderDataLifecycleQosPolicy()
        : QosPolicy(READERDATALIFECYCLE_QOS_POLICY_NAME),
          autopurge_nowriter_samples_delay(Duration::duration_infinite()),
          autopurge_disposed_samples_delay(Duration::duration_infinite())
    {
    }
    Duration_t autopurge_nowriter_samples_delay;
    Duration_t autopurge_disposed_samples_delay;
};

class GS_DDS4CPP_API DurabilityServiceQosPolicy : public QosPolicy
{
public:
    DurabilityServiceQosPolicy()
        : QosPolicy(DURABILITYSERVICE_POLICY_NAME),
          service_cleanup_delay(Duration::duration_zero()),
          history_kind(KEEP_LAST_HISTORY_QOS),
          history_depth(1),
          max_samples(LENGTH_UNLIMITED),
          max_instances(LENGTH_UNLIMITED),
          max_samples_per_instance(LENGTH_UNLIMITED)
    {
    }

public:
    Duration_t service_cleanup_delay;
    HistoryQosPolicyKind history_kind;
    QosPolicyLong_t history_depth;
    QosPolicyLong_t max_samples;
    QosPolicyLong_t max_instances;
    QosPolicyLong_t max_samples_per_instance;
};

class GS_DDS4CPP_API DomainParticipantFactoryQos
{
public:
    EntityFactoryQosPolicy entity_factory;
};

__GS_DDS4CPP_END_DECLS

#endif