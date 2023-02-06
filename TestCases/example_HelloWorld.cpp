#include <thread>
#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/types.h"


int demo_01();

int main()
{
    print_something();

    struct hmw_ds ds = {1,2};
    
    hmw_1();
    hmw_2(3);
    hmw_3(&ds);
    hmw_4(5,6);

    demo_01();

    return 0;
}

int demo_01()
{
    hmw_domain_participant_t * participant = hmw_create_domain_participant(
        20, nullptr);
    
    hmw_topic_t * topic = hmw_create_topic(participant, "HelloWorldTopic");

    hmw_publisher_t * publisher = hmw_create_publisher(participant, nullptr);
    hmw_subscriber_t * subscriber = hmw_create_subscriber(participant, nullptr);

    hmw_datawriter_t * datawriter = hmw_create_datawriter(publisher, topic);
    hmw_datareader_t * datareader = hmw_create_datareader(subscriber, topic);

    while (1) {
        hmw_write(datawriter);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    return 0;
}
