<<<<<<< HEAD
#include <iostream>
#include "HmwUnderlayMessage.hpp"

int main()
{
    HmwUnderlayMessage::Enable();
    HmwUnderlayMessage* msg = new HmwUnderlayMessage();
    std::vector<uint8_t> vec = {'1', '2', '3'};
    msg->timestamp(11223344);
    msg->seq(2345);
    msg->data(vec);
    msg->datatype(vec);
    msg->seq_num(6789);
    msg->sender_id(vec);
    msg->spare_id(vec);

    std::cout << "timestamp = " << msg->timestamp() << std::endl;
    std::cout << "seq = " << msg->seq() << std::endl;
    std::cout << "data = " << msg->data().size() << std::endl;
    std::cout << "datatype = " << msg->datatype().size() << std::endl;
    std::cout << "seq_num = " << msg->seq_num() << std::endl;
    std::cout << "sender_id = " << msg->sender_id().size() << std::endl;
    std::cout << "spare_id = " << msg->spare_id().size() << std::endl;

    {
        HmwUnderlayMessage msg1;
        HmwUnderlayMessage msg2;
        HmwUnderlayMessage msg3;
    }


    std::cout << "type support ptr = " << HmwUnderlayMessage::GetTypeSupport() << std::endl;

    delete msg;

    HmwUnderlayMessage::Disable();
=======
#include <iostream>
#include "HmwUnderlayMessage.hpp"

int main()
{
    HmwUnderlayMessage::Enable();
    HmwUnderlayMessage* msg = new HmwUnderlayMessage();
    std::vector<uint8_t> vec = {'1', '2', '3'};
    msg->timestamp(11223344);
    msg->seq(2345);
    msg->data(vec);
    msg->datatype(vec);
    msg->seq_num(6789);
    msg->sender_id(vec);
    msg->spare_id(vec);

    std::cout << "timestamp = " << msg->timestamp() << std::endl;
    std::cout << "seq = " << msg->seq() << std::endl;
    std::cout << "data = " << msg->data().size() << std::endl;
    std::cout << "datatype = " << msg->datatype().size() << std::endl;
    std::cout << "seq_num = " << msg->seq_num() << std::endl;
    std::cout << "sender_id = " << msg->sender_id().size() << std::endl;
    std::cout << "spare_id = " << msg->spare_id().size() << std::endl;

    {
        HmwUnderlayMessage msg1;
        HmwUnderlayMessage msg2;
        HmwUnderlayMessage msg3;
    }


    std::cout << "type support ptr = " << HmwUnderlayMessage::GetTypeSupport() << std::endl;

    delete msg;

    HmwUnderlayMessage::Disable();
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
}