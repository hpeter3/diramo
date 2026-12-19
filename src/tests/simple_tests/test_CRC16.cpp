/*
 * test_CRC16.cpp
 * Author: Peter Adam Homolya
 * Purpose: Simple CRC16 test
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

// TODO: assertions

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string_view>
#include "../../util/CRC16.h"
#include <boost/crc.hpp>

using namespace std::literals; //cppreference
int main()
{
    constexpr std::string_view test = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."sv;

    CCRC16 crc;

    crc.reset();
    crc.update(test.data(), test.size());

    uint16_t result = crc.value();
    //uint16_t raw = crc.no_inversion();

    using CRC16boost = boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;
    CRC16boost crc2;
    crc2.process_bytes(test.data(), test.size());
    uint16_t result2 = crc2.checksum();
    
    if(result != result2) {
        std::cerr << "ERROR: CRC16 from boost::crc_optimal differs from our CRC16 implementation!" << std::endl;
        return 1;
    }else {
        std::cout << "OK: CRC16 from boost::crc_optimal matches our CRC16 implementation." << std::endl;
    }

    using CRC16boost2 = boost::crc_basic<16>;
    CRC16boost2 crc3(0x1021, 0xFFFF, 0xFFFF, false, false);
    crc3.process_bytes(test.data(), test.size());
    uint16_t result3 = crc3.checksum();

    if(result != result3) {
        std::cerr << "ERROR: CRC16 from boost::crc_basic differs from our CRC16 implementation!" << std::endl;
        return 1;
    }else {
        std::cout << "OK: CRC16 from boost::crc_basic matches our CRC16 implementation." << std::endl;
    }


    return 0;


}
