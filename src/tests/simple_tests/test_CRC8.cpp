/*
 * test_CRC8.cpp
 * Author: Peter Adam Homolya
 * Purpose: Testing the CRC8 calculation
 * SPDX-License-Identifier: <TODO>
*/

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string_view>

#include "../../util/CRC8.hpp"
// g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_CRC8.cpp ../../util/CRC8.cpp
using namespace std::literals;

int main()
{
    std::string_view test = "12345678"sv;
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

    return 0;
}
