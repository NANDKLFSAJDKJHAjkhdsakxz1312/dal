#include <thread>
#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"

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
        20, nullptr, nullptr, 0);
    hmw_topic_t * topic = hmw_domain_participant_create_topic(
        participant, 0, 0, nullptr, nullptr, 0);

    hmw_publisher_t * publisher = hmw_domain_participant_create_publisher(
        participant, nullptr, nullptr, 0);
    hmw_subscriber_t * subscriber = hmw_domain_participant_create_subscriber(
        participant, nullptr, nullptr, 0);

    hmw_datawriter_t * datawriter = hmw_publisher_create_datawriter(
        publisher, topic, nullptr, nullptr, 0);
    hmw_datareader_t * datareader = hmw_subscriber_create_datareader(
        subscriber, (hmw_topic_description_t *)topic, nullptr, nullptr, 0);
    return 0;
}
