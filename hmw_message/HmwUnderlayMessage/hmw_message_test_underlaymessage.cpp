#include <gtest/gtest.h>
#include <iostream>
#include <cstring>
#include "HmwUnderlayMessage.hpp"

TEST(test_underlaymessage, test_hmw_message)
{
    const int DATA_LEN = 2;
    const int DATATYPE_LEN = 3;
    const int SENDER_ID_LEN = 4;
    const int SPARE_ID_LEN = 5;

    HmwUnderlayMessage::Enable();
    HmwUnderlayMessage* msg = new HmwUnderlayMessage();
    uint8_t arr[6] = {1, 2, 3, 4, 5 ,6};
    uint8_t* ptr = nullptr;
    msg->timestamp(11223344);
    msg->seq(2345);
    msg->seq_num(6789);
    msg->set_data_length(DATA_LEN);
    ptr = msg->get_data_ptr();
    memcpy(ptr, arr, DATA_LEN);

    msg->set_datatype_length(DATATYPE_LEN);
    ptr = msg->get_datatype_ptr();
    memcpy(ptr, arr, DATATYPE_LEN);

    msg->set_sender_id_length(SENDER_ID_LEN);
    ptr = msg->get_sender_id_ptr();
    memcpy(ptr, arr, SENDER_ID_LEN);

    msg->set_spare_id_length(SPARE_ID_LEN);
    ptr = msg->get_spare_id_ptr();
    memcpy(ptr, arr, SPARE_ID_LEN);

    EXPECT_EQ(msg->timestamp(), 11223344) << "timestamp = " << msg->timestamp();
    EXPECT_EQ(msg->seq(), 2345) << "seq = " << msg->seq();
    EXPECT_EQ(msg->seq_num(), 6789) << "seq_num = " << msg->seq_num();

    printf("data = ");
    ptr = msg->get_data_ptr();
    for (int i = 0; i < msg->get_data_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    EXPECT_EQ(ptr[0], 1);
    EXPECT_EQ(ptr[1], 2);

    printf("datatype = ");
    ptr = msg->get_datatype_ptr();
    for (int i = 0; i < msg->get_datatype_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    EXPECT_EQ(ptr[0], 1);
    EXPECT_EQ(ptr[1], 2);
    EXPECT_EQ(ptr[2], 3);

    printf("sender_id = ");
    ptr = msg->get_sender_id_ptr();
    for (int i = 0; i < msg->get_sender_id_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    EXPECT_EQ(ptr[0], 1);
    EXPECT_EQ(ptr[1], 2);
    EXPECT_EQ(ptr[2], 3);
    EXPECT_EQ(ptr[3], 4);

    printf("spare_id = ");
    ptr = msg->get_spare_id_ptr();
    for (int i = 0; i < msg->get_spare_id_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    EXPECT_EQ(ptr[0], 1);
    EXPECT_EQ(ptr[1], 2);
    EXPECT_EQ(ptr[2], 3);
    EXPECT_EQ(ptr[3], 4);
    EXPECT_EQ(ptr[4], 5);

    {
        HmwUnderlayMessage msg1;
        HmwUnderlayMessage msg2;
        HmwUnderlayMessage msg3;
    }

    EXPECT_NE(HmwUnderlayMessage::GetTypeSupport(), nullptr) << "type support ptr = "
        << HmwUnderlayMessage::GetTypeSupport();

    delete msg;

    HmwUnderlayMessage::Disable();
}