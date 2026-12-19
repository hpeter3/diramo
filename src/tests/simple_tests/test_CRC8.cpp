/*
 * test_CRC8.cpp
 * Author: Peter Adam Homolya
 * Purpose: Testing the CRC8 calculation
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string_view>
#include <boost/crc.hpp>

#include "../../util/CRC8.hpp"
// g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_CRC8.cpp ../../util/CRC8.cpp
using namespace std::literals;

/*
Review on CRC8:
the util/CRC8 might be a waste of time tbh:

    For our usecase:
    CRC8
    poly: 0x1D
    initval: 0xFF
    XOR: 0xFF
    Reflect input/output: false
    boost::crc_optimal<8, 0x1D, 0xFF, 0xFF, false, false> crc;
    achieves the same thing and might have better optimization --> TODO check

*/

int main()
{
    constexpr std::string_view test = "12345678"sv;
    //std::uint8_t test = 
    // Test update()
    CRC8 crc;
    crc.reset();
    crc.update(test.data(), test.size());

    const std::uint8_t updateResult = crc.value();

    // Test compute()
    const std::uint8_t computeResult =
        CRC8::compute(test.data(), test.size());

    std::cout << "Input: " << test << std::endl;
    std::cout << "CRC (update):  0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << static_cast<unsigned>(updateResult) << std::endl;
    std::cout << "CRC (compute): 0x" << std::setw(2) << std::setfill('0') << static_cast<unsigned>(computeResult) << std::endl;

    if (updateResult != computeResult) {
        std::cerr << "ERROR: update() and compute() differ!" << std::endl;
        return 1;
    }
    // assert test value for "12345678" is 0x0B
    if(test == "12345678"sv && updateResult != 0x0B) {
        std::cerr << "ERROR: CRC for \"12345678\" should be 0x0B, but got 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << static_cast<unsigned>(updateResult) << std::endl;
        return 1;
    }
    std::cout << "OK" << std::endl;

    boost::crc_optimal<8, 0x1D, 0xFF, 0xFF, false, false> crc2;

    crc2.process_bytes(test.data(), test.size());

    //const std::uint8_t result = static_cast<std::uint8_t>(crc2.checksum());
    const std::uint8_t result = crc2.checksum();
    
    if(result != updateResult && result != computeResult) {
        std::cerr << "ERROR: CRC8 from boost::crc_optimal differs from our CRC8 implementation!" << std::endl;
        return 1;
    }else {
        std::cout << "OK: CRC8 from boost::crc_optimal matches our CRC8 implementation." << std::endl;
    }

    // TODO: test with things other than string_view (crc3.process_bits test)
    using CRC8boost = boost::crc_basic<8>;
    CRC8boost crc3(0x1D, 0xFF, 0xFF, false, false);

    crc3.process_bytes(test.data(), test.size());
    const std::uint8_t result3 = crc3.checksum();

    if(result3 != updateResult && result3 != computeResult) {
        std::cerr << "ERROR: CRC8 from boost::crc_basic differs from our CRC8 implementation!" << std::endl;
        return 1;
    }else {
        std::cout << "OK: CRC8 from boost::crc_basic matches our CRC8 implementation." << std::endl;
    }

/*
        using CRC8boost = boost::crc_basic<8>;
    CRC8boost crc(0x1D, 0xFF, 0xFF, false, false);

    bits.forEachBit([&crc](bool bit) {
        crc.process_bit(bit);
    });

    //hmmm
    if(isModeE(fac)) {
        for(int i = 0; i < 4; ++i) {
            crc.process_bit(0); // append 4 bits of 0 for mode E
        }
    }

    //const std::uint8_t crcValue = static_cast<std::uint8_t>(crc.checksum());
    const std::uint8_t crcValue = crc.checksum();
*/


    return 0;
}
