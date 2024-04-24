/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_DMABUFHEAP_TOPIC_SELECTOR_
#define _DAL_DMABUFHEAP_TOPIC_SELECTOR_

#include <string>
#include <unordered_set>

namespace dal_dmabufheap {

class DmaBufHeapTopicSelector
{
protected:
    DmaBufHeapTopicSelector();
    static DmaBufHeapTopicSelector* singleton_;

public:
    DmaBufHeapTopicSelector(DmaBufHeapTopicSelector& other) = delete;
    void operator=(const DmaBufHeapTopicSelector&) = delete;
    static DmaBufHeapTopicSelector* GetInstance();

    bool IsDbhTopic(const std::string& topic);
    bool IsMixedTopic(const std::string& topic);

private:
    std::unordered_set<std::string> dbh_topics_;
    std::unordered_set<std::string> mixed_topics_;
};

}  // namespace dal_dmabufheap

#endif  // _DAL_DMABUFHEAP_TOPIC_SELECTOR_