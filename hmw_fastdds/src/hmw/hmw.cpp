/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"

void hmw_1(void)
{
    std::cout << "hmw_1" << std::endl;
}

int hmw_2(int a)
{
    std::cout << "hmw_2:" << a << std::endl;

    return 0;
}

void hmw_3(struct hmw_ds* ds)
{
    std::cout << "hmw_3: a = " << ds->_a << ", b = " << ds->_b << std::endl;
}

void hmw_4(int a, int b)
{
    std::cout << "hmw_4: " << a + b << std::endl;
}
