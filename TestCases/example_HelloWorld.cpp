#include <thread>
#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/domain_participant.h"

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
    hmw_create_domain_participant(20, nullptr, nullptr, 0);
    hmw_delete_domain_participant(nullptr);
    return 0;
}
