#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"
#include "hmw/types.h"

void hmw_1(void)
{
    std::cout << "hmw_1" << std::endl;
}

int hmw_2(int a)
{
    std::cout << "hmw_2:" << a << std::endl;

    return 0;
}

void hmw_3(struct hmw_ds * ds)
{
    std::cout << "hmw_3: a = " << ds->_a  << ", b = " << ds->_b << std::endl;
}

void hmw_4(int a, int b)
{
    std::cout << "hmw_4: " << a+b << std::endl;
}