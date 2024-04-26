#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

#include "dal_fastdds/dbh/DalDbhBestEffortReader.hpp"

DalDbhBestEffortReader::DalDbhBestEffortReader() {}

DalDbhBestEffortReader::~DalDbhBestEffortReader() {}

bool DalDbhBestEffortReader::CreateDbhRecvNotifyWriter()
{
    return true;
}

bool DalDbhBestEffortReader::CreateDbhSendNotifyReader()
{
    DataReaderQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;
    f_qos.durability().kind = VOLATILE_DURABILITY_QOS;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_qos.data_sharing().off();
#endif

    std::cout << "DalDbhBestEffortReader::CreateDbhSendNotifyReader" << std::endl;
    dbh_send_notify_reader_ = fastdds_sub_->create_datareader(dbh_send_notify_topic_,
                                                              f_qos,
                                                              dbh_send_notify_reader_listener_,
                                                              dbh_send_notify_reader_status_mask_);
    if (dbh_send_notify_reader_) {
        return true;
    }
    return false;
}

bool DalDbhBestEffortReader::SendDbhRecvNotifyMsg()
{
    return true;
}

void DalDbhBestEffortReader::SetDbhRecvNotifyMsg()
{
    return;
}