/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_REF_COUNT_HPP_
#define _DAL_RTICONNEXTDDS_REF_COUNT_HPP_

#include <atomic>

class ReferenceCount
{
public:
    void Decrease()
    {
        uint32_t current_reference_count = reference_count_.load();
        do {
            if (current_reference_count == 0)
                return;
        } while (!reference_count_.compare_exchange_strong(current_reference_count,
                                                           current_reference_count - 1));
    }
    uint32_t Get()
    {
        return reference_count_.load();
    }
    void Increase()
    {
        reference_count_.fetch_add(1);
    }

private:
    std::atomic<uint32_t> reference_count_ = { };
};

#endif  // _DAL_RTICONNEXTDDS_REF_COUNT_HPP_