/*
* CRC16_table_gen.cpp
* Author: Peter Adam Homolya
* Purpose: creates the table for CRC16.cpp
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#include <fstream>
#include <iomanip>
#include <iostream>
#include <cstdint>

int main()
{
    constexpr uint16_t polynomial = 0x1021;
    std::ofstream out("crc16_table.txt");
    if (!out)
    {
        std::cerr << "Failed to create output file." << std::endl;
        return 1;
    }
    
    out << std::uppercase << std::hex;
    out << "    "; //first line is missing the four spaces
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
        out << "0x" << std::setw(4) << std::setfill('0') << crc;
        
        if (i != 255)
            out << ",";
        if ((i + 1) % 8 == 0)
            out << std::endl <<"    ";
        else
            out << ' ';
    }
    out.close();
    std::cout << "Done." << std::endl;
    return 0;
}
