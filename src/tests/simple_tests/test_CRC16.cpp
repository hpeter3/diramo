/*
 * test_CRC16.cpp
 * Author: Peter Adam Homolya
 * Purpose: Simple CRC16 test
 * SPDX-License-Identifier: <TODO>
*/

// TODO: assertions

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string_view>
#include "../../util/CRC16.h"
using namespace std::literals; //cppreference
int main()
{
    std::string_view test = "123456789"sv;

    CCRC16 crc;

    crc.reset();
    crc.update(test.data(), test.size());

    uint16_t result = crc.value();
    uint16_t raw = crc.no_inversion();

    std::cout << "Input: " << test << std::endl;

    std::cout << "CRC (inverted): 0x"
              << std::hex << std::uppercase << std::setw(4)
              << std::setfill('0') << result << std::endl;

    std::cout << "CRC (raw):      0x"
              << std::hex << std::uppercase << std::setw(4)
              << std::setfill('0') << raw << std::endl;

    return 0;
}
