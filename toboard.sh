ip=10.28.10.88
pwd=''
if (($# == 1))
then
    ip=$1
    pwd=$2
fi
# sshpass -p pwd scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddscpp.so root@$ip:/userdata/zh/hmw
# sshpass -p pwd scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddsc.so root@$ip:/userdata/zh/hmw
# sshpass -p pwd scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddscore.so root@$ip:/userdata/zh/hmw

sshpass -p pwd scp /home/hui.zhang/hmw/build/hmw/libhmw.so* root@$ip:/userdata/zh/hmw
sshpass -p pwd scp /home/hui.zhang/hmw/build/hmw_rticonnextdds/*.so* root@$ip:/userdata/zh/hmw

sshpass -p pwd scp /home/hui.zhang/hmw/build/hmw_rticonnextdds/test/hmw_rticonnextdds_test_* root@$ip:/userdata/zh/hmw
sshpass -p pwd scp /home/hui.zhang/hmw/build/hmw_message/HmwUnderlayMessage/hmw_message_test_underlaymessage root@$ip:/userdata/zh/hmw
sshpass -p pwd scp /home/hui.zhang/hmw/build/hmw_message/HmwUnderlayMessage/rticonnextdds_UnderlayMessage/*.so* root@$ip:/userdata/zh/hmw
sshpass -p pwd scp /home/hui.zhang/hmw/build/TestCases/HelloWorld/hmw_testcase_* root@$ip:/userdata/zh/hmw

sshpass -p pwd scp /home/hui.zhang/hmw/runtest.sh root@$ip:/userdata/zh/hmw

## manually
# scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddscpp.so root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddsc.so root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/rti_connext_dds-6.1.1/lib/armv8Linux4gcc7.3.0/libnddscore.so root@$ip:/userdata/zh/hmw

# scp /home/hui.zhang/hmw/build/hmw/libhmw.so* root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/hmw/build/hmw_rticonnextdds/*.so* root@$ip:/userdata/zh/hmw

# scp /home/hui.zhang/hmw/build/hmw_rticonnextdds/test/test_participant_monitor root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/hmw/build/hmw_rticonnextdds/test/hmw_rticonnextdds_test_* root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/hmw/build/hmw_message/HmwUnderlayMessage/hmw_message_test_underlaymessage root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/hmw/build/hmw_message/HmwUnderlayMessage/rticonnextdds_UnderlayMessage/*.so* root@$ip:/userdata/zh/hmw
# scp /home/hui.zhang/hmw/build/TestCases/HelloWorld/hmw_testcase_* root@$ip:/userdata/zh/hmw

# scp /home/hui.zhang/hmw/runtest.sh root@$ip:/userdata/zh/hmw
