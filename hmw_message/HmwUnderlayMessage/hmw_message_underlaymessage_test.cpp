#include <iostream>
#include <cstring>
#include "HmwUnderlayMessage.hpp"

int main()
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

    std::cout << "timestamp = " << msg->timestamp() << std::endl;
    std::cout << "seq = " << msg->seq() << std::endl;
    std::cout << "seq_num = " << msg->seq_num() << std::endl;
    printf("data = ");
    ptr = msg->get_data_ptr();
    for (int i = 0; i < msg->get_data_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    printf("datatype = ");
    ptr = msg->get_datatype_ptr();
    for (int i = 0; i < msg->get_datatype_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    printf("sender_id = ");
    ptr = msg->get_sender_id_ptr();
    for (int i = 0; i < msg->get_sender_id_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    printf("spare_id = ");
    ptr = msg->get_spare_id_ptr();
    for (int i = 0; i < msg->get_spare_id_length(); i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    {
        HmwUnderlayMessage msg1;
        HmwUnderlayMessage msg2;
        HmwUnderlayMessage msg3;
    }


    std::cout << "type support ptr = " << HmwUnderlayMessage::GetTypeSupport() << std::endl;

    delete msg;

    HmwUnderlayMessage::Disable();
}