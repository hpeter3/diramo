/*
* CRC16_table_gen.cpp
* Authors: Peter Adam Homolya, Ádám Kiss PhD
* Purpose: creates the table for CRC16.cpp
* SPDX-License-Identifier: <TODO>
*/
#pragma once
#include <cstdint>

namespace{
consteval std::array<uint16_t, 256> lut_generator(){
    std::array<uint16_t, 256> ret;		
    uint16_t polynomial = 0x1021;
    for (int i = 0; i < 256; ++i)
    {
        uint16_t crc = static_cast<uint16_t>(i << 8);

        for (int bit = 0; bit < 8; ++bit)
        {
            if (crc & 0x8000)
                crc = (crc << 1) ^ polynomial;
            else
                crc <<= 1;
        }

        crc &= 0xFFFF;
	ret[i]=static_cast<uint16_t>(crc);
    }
    return ret;
}
}

struct es201_980_annex_D_CRC16_polynom{
	const static constexpr std::array<uint16_t, 256> lut_table = lut_generator();
};
