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

// TODO

