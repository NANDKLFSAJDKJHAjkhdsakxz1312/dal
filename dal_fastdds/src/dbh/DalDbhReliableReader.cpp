#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>

#include "dal_fastdds/dbh/DalDbhReliableReader.hpp"

DalDbhReliableReader::DalDbhReliableReader()
{

}

DalDbhReliableReader::~DalDbhReliableReader()
{

}

bool DalDbhReliableReader::CreateDbhRecvNotifyWriter()
{
    DataWriterQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    dbh_recv_notify_publisher_ = fastdds_participant_->create_publisher(PUBLISHER_QOS_DEFAULT);
    dbh_recv_notify_writer_ = dbh_recv_notify_publisher_->create_datawriter(
        dbh_recv_notify_topic_, f_qos, nullptr, StatusMask::all());
    if (dbh_recv_notify_writer_)
        return true;
    return false;
}

bool DalDbhReliableReader::CreateDbhSendNotifyReader()
{
    DataReaderQos f_qos;
    f_qos.reliability().kind = RELIABLE_RELIABILITY_QOS;
    f_qos.history().kind = KEEP_ALL_HISTORY_QOS;
    f_qos.history().depth = 5;

    dbh_send_notify_reader_ = fastdds_sub_->create_datareader(dbh_send_notify_topic_,
                                                              f_qos,
                                                              dbh_send_notify_reader_listener_,
                                                              dbh_send_notify_reader_status_mask_);
    if (dbh_send_notify_reader_) {
        return true;
    }
    return false;
}