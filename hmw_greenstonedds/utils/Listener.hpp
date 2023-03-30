#ifndef __LISTENER_HPP__
#define __LISTENER_HPP__

#include "dds.h"
#include <atomic>

const std::string QOS_POLICY_NAMES[23] = {"", USERDATA_QOS_POLICY_NAME, DURABILITY_QOS_POLICY_NAME, PRESENTATION_QOS_POLICY_NAME, DEADLINE_QOS_POLICY_NAME, 
						LATENCYBUDGET_QOS_POLICY_NAME, OWNERSHIP_QOS_POLICY_NAME, OWNERSHIPSTRENGTH_QOS_POLICY_NAME, LIVELINESS_QOS_POLICY_NAME, 
						TIMEBASEDFILTER_QOS_POLICY_NAME, PARTITION_QOS_POLICY_NAME, RELIABILITY_QOS_POLICY_NAME, DESTINATIONORDER_QOS_POLICY_NAME, 
						HISTORY_QOS_POLICY_NAME, RESOURCELIMITS_QOS_POLICY_NAME, ENTITYFACTORY_QOS_POLICY_NAME, WRITERDATALIFECYCLE_QOS_POLICY_NAME, 
						READERDATALIFECYCLE_QOS_POLICY_NAME, TOPICDATA_QOS_POLICY_NAME, GROUPDATA_QOS_POLICY_NAME, LIFESPAN_QOS_POLICY_NAME, DURABILITYSERVICE_POLICY_NAME};
						
class MyWriterListener : public dds::pub::DataWriterListener
{
protected:

	std::atomic_int n_matched_{0};

public:

	MyWriterListener() {}
	
	virtual ~MyWriterListener() {}

	virtual void on_publication_matched(DataWriter_out writer, const dds::core::status::PublicationMatchedStatus& status)
	{
		
		if (status.current_count_change() == 1) {
			n_matched_++;
			std::cout << "[GSDDS on_publication_matched] A new datareader has been matched." << std::endl;
		}
		else {
			n_matched_--;
        	std::cout << "[GSDDS on_publication_matched] A datareader just left and has been unmatched." << std::endl;

		}
	}

    virtual void on_liveliness_lost(DataWriter_out dataWriter, dds::core::status::LivelinessLostStatus& status) {
		std::cout << "[GSDDS on_liveliness_lost] total_count_change: " << status.total_count_change() << "." << std::endl;
	}

	virtual void on_offered_incompatible_qos(DataWriter_out dataWriter, const dds::core::status::OfferedIncompatibleQosStatus& status) {
		QosPolicyId_t policeId;
		std::cout << "[GSDDS on_offered_incompatible_qos] last_policy_name: " << QOS_POLICY_NAMES[status.last_policy_id()] << "." << std::endl;
	}

	virtual void on_offered_deadline_missed(
                DataWriter_out dataWriter,
                const dds::core::status::OfferedDeadlineMissedStatus& status) {
		std::cout << "[GSDDS on_offered_deadline_missed] total_count_change: " << status.total_count_change() << std::endl;
	}

	uint32_t getNumberOfMatched() const
	{
		return n_matched_;
	}
};


class MyReaderListener : public dds::sub::DataReaderListener
{
protected:

	std::atomic_int n_matched_{0};

public:

	MyReaderListener() {}
	
	virtual ~MyReaderListener() {}

	virtual void on_subscription_matched(dds::sub::DataReader* reader, dds::core::status::SubscriptionMatchedStatus& status)
	{
		if (status.current_count_change() == 1) {
			n_matched_++;
			std::cout << "[GSDDS on_subscription_matched] A new datawriter has been matched." << std::endl;
		}
		else {
			n_matched_--;
        	std::cout << "[GSDDS on_subscription_matched] A datawriter just left and has been unmatched." << std::endl;

		}
	}

	virtual void on_data_available(dds::sub::DataReader* reader) {}

    virtual void on_liveliness_changed(dds::sub::DataReader* reader, dds::core::status::LivelinessChangedStatus& status) {
		std::cout << "[GSDDS on_liveliness_changed] alive_count: " << status.alive_count() << "." << std::endl;
	}

	virtual void on_requested_incompatible_qos(dds::sub::DataReader* reader, dds::core::status::RequestedIncompatibleQosStatus& status) {
		std::cout << "[GSDDS on_requested_incompatible_qos]  last_policy_id: " << QOS_POLICY_NAMES[status.last_policy_id()] << "." << std::endl;
	}

	virtual void on_requested_deadline_missed(DataReader_out reader, dds::core::status::RequestedDeadlineMissedStatus &status) {
		std::cout << "[GSDDS on_offered_deadline_missed] total_count_change: " << status.total_count_change() << std::endl;
	}

	uint32_t getNumberOfMatched() const
	{
		return n_matched_;
	}

private:
	const char* ReasonEnums[4] = {"NOT_REJECT", "REJECTED_BY_INSTANCE_LIMIT", "REJECTED_BY_SAMPLE_LIMIT", "REJECTED_BY_SANMPLES_PRE_INSTANCE_LIMIT"};
};


#endif