/*
* CRC16.cpp
* Author: Peter Adam Homolya
* Purpose: Implementing CRC16-CCIT (ETSI ES 201 980 V4.3.1 Annex D)
* SPDX-License-Identifier: <TODO>
*/

#include "CRC16.h"

void CCRC16::reset() {
  m_crc = initVal;
}

void CCRC16::update(uint8_t byte) {
    uint8_t index = static_cast<uint8_t>((m_crc >> 8) ^ byte);
    m_crc = static_cast<uint16_t>((m_crc << 8) ^ table[index]);
}

void CCRC16::update(const void* data, std::size_t length) {
    auto p = static_cast<const uint8_t*>(data);

    while (length--)
    {
        update(*p++);
    }
}

uint16_t CCRC16::compute(const void* data, std::size_t length) {
    CCRC16 crc;
    crc.update(data, length);
    return crc.value();
}
