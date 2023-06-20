echo "*****************************************"
echo "*                                       *"
echo "*       HMW Rti Unit Test               *"
echo "*                                       *"
echo "*****************************************"
date
echo "*****************************************"

echo "[===hmw_message_test_underlaymessage===]"
./hmw_message_test_underlaymessage

echo "[===hmw_rticonnextdds_test_convert_ret_type===]"
hmw_rticonnextdds_test_convert_ret_type

echo "[===hmw_rticonnextdds_test_convert_status===]"
./hmw_rticonnextdds_test_convert_status

echo "[===hmw_rticonnextdds_test_convert_statusmask===]"
./hmw_rticonnextdds_test_convert_statusmask

echo "[===hmw_rticonnextdds_test_convert_guid===]"
./hmw_rticonnextdds_test_convert_guid

echo "[===hmw_rticonnextdds_test_convert_instance_handle===]"
./hmw_rticonnextdds_test_convert_instance_handle

echo "[===hmw_rticonnextdds_test_convert_sample_info===]"
./hmw_rticonnextdds_test_convert_sample_info

echo "[===hmw_rticonnextdds_test_convert_qos===]"
./hmw_rticonnextdds_test_convert_qos

echo "[===hmw_rticonnextdds_test_identifier===]"
./hmw_rticonnextdds_test_identifier

echo "[===hmw_rticonnextdds_test_log===]"
./hmw_rticonnextdds_test_log

echo "[===hmw_rticonnextdds_test_domain_participant===]"
./hmw_rticonnextdds_test_domain_participant

echo "[===hmw_rticonnextdds_test_publisher===]"
./hmw_rticonnextdds_test_publisher

echo "[===hmw_rticonnextdds_test_subscriber===]"
./hmw_rticonnextdds_test_subscriber
