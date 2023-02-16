#include <gtest/gtest.h>

#include "hmw/allocator.h"
#include "hmw/utils.h"

TEST(test_hmw_allocator, hmw_allocate_free) {
    void * ptr = hmw_allocate(100u);
    EXPECT_NE(ptr, nullptr);
    hmw_free(ptr);
}

TEST(test_hmw_allocator, hmw_domain_participant_allocate_free) {
    hmw_domain_participant_t * ptr = hmw_domain_participant_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_domain_participant_free(ptr);
}

TEST(test_hmw_allocator, hmw_topic_allocate_free) {
    hmw_topic_t * ptr = hmw_topic_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_topic_free(ptr);
}


TEST(test_hmw_allocator, hmw_topic_desc_allocate_free) {
    hmw_topic_description_t * ptr = hmw_topic_description_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_topic_description_free(ptr);
}

TEST(test_hmw_allocator, hmw_pubsub_allocate_free) {
    hmw_publisher_t * ptr = hmw_publisher_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_publisher_free(ptr);

    hmw_subscriber_t * ptr = hmw_subscriber_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_subscriber_free(ptr);

    hmw_datawriter_t * ptr = hmw_datawriter_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_datawriter_free(ptr);

    hmw_datareader_t * ptr = hmw_datareader_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_datareader_free(ptr);  
}

TEST(test_hmw_allocator, hmw_listener_allocate_free) {
     hmw_domain_participant_listener_t * ptr = hmw_domain_participant_listener_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_domain_participant_listener_free(ptr);    
}

TEST(test_hmw_allocator, hmw_qos_allocate_free) {
    hmw_domain_participant_qos_t * ptr = hmw_domain_participant_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_domain_participant_qos_free(ptr);

    hmw_topic_qos_t * ptr = hmw_topic_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_topic_qos_free(ptr);

    hmw_publisher_qos_t * ptr = hmw_publisher_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_publisher_qos_free(ptr);

    hmw_subscriber_qos_t * ptr = hmw_subscriber_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_subscriber_qos_free(ptr);

    hmw_datawriter_qos_t * ptr = hmw_datawriter_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_datawriter_qos_free(ptr);

    hmw_datareader_qos_t * ptr = hmw_datareader_qos_allocate();
    EXPECT_NE(ptr, nullptr);
    hmw_datareader_qos_free(ptr);
}



