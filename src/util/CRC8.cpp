/*
 * CRC8.hpp
 * Author: Peter Adam Homolya
 * Purpose: Implementing CRC8 calculation according to ETSI ES 201 980
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "CRC8.hpp"

// TODO: create a test_CRC8.cpp 
// we probably don't need a table, since the performance gain is negligible

void CRC8::reset() {
    m_crc = initVal;
}

void CRC8::update(std::uint8_t byte) {
    // cast unsigned to avoid compiler warning
    for(unsigned i = 8; i -- > 0; ) {
        updateBit(((static_cast<unsigned>(byte) >> i) & 1U) != 0);        
    }
}

void CRC8::update(const void* data, std::size_t length) {
    auto p = static_cast<const std::uint8_t*>(data);

    while (length--)
    {
        update(*p++);
    }
}


void CRC8::updateBit(bool bit) {
    // TODO
    const bool msb = (m_crc & 0x80) != 0;
    m_crc = static_cast<std::uint8_t>(m_crc << 1);
    if (msb ^ bit) {
        m_crc ^= polyVal; 
    }
}

void CRC8::update(const BitIO& bits) {
    // thx VSCode :^)
    bits.forEachBit([this](bool bit) {
        updateBit(bit);
    });
}


std::uint8_t CRC8::compute(const void* data, std::size_t length) {
    CRC8 crc;
    crc.update(data, length);
    return crc.value();
}

std::uint8_t CRC8::compute(const std::vector<std::uint8_t>& data) {
    return compute(data.data(), data.size());
}

std::uint8_t CRC8::compute(const BitIO& bits) {
    CRC8 crc;
    crc.update(bits);
    return crc.value();
}
