#include <iostream>

#include "dds/init.h"
#include "dds/dds.h"
#include "dds/types.h"

void dds_1(void)
{
    std::cout << "dds_1" << std::endl;
}

int dds_2(int a)
{
    std::cout << "dds_2:" << a << std::endl;

    return 0;
}

void dds_3(struct dds_ds * ds)
{
    std::cout << "dds_3: a = " << ds->_a  << ", b = " << ds->_b << std::endl;
}

void dds_4(int a, int b)
{
    std::cout << "dds_4: " << a+b << std::endl;
}