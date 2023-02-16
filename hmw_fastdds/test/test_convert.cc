#include <gtest/gtest.h>

#include "../src/domain_participant.cpp"

TEST(test_hmw_statusmask_convert, hmw_statusmask_convert) {
    StatusMask mask;
    hmw_status_mask_to_fastdds_statusmask(0x00000001 << 8u, &mask);
    EXPECT_TRUE(mask.is_active(StatusMask(0x00000001 << 8u)));
    EXPECT_FALSE(mask.is_active(StatusMask(0x00000001 << 7u)));
}
