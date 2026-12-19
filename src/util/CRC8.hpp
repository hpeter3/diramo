/*
 * CRC8.hpp
 * Author: Peter Adam Homolya
 * Purpose: Implementing CRC8 calculation according to ETSI ES 201 980
 * SPDX-License-Identifier: GPL-3.0-or-later
*/
#pragma once

#include "BitIO.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

class CRC8 {
public:
    CRC8() = default;
    
    void reset();
    void update(std::uint8_t byte);
    void update(const void* data, std::size_t length);

    void update(const BitIO& bits);

    void operator()(std::uint8_t byte) {
        update(byte);
    }

    void operator()(const void* data, std::size_t length) {
        update(data, length);
    }

    void operator()(const BitIO& bits) {
        update(bits);
    }

    std::uint8_t value() const {
        // according to ETSI ES 201 980 V4.3.1 Annex D:
        // "The CRC shall be inverted (1's complement) prior to transmission."
        return static_cast<std::uint8_t>(~m_crc);
    }

    std::uint8_t no_inversion() const {
        return m_crc;
    }

    explicit operator std::uint8_t() const {
        return value();
    }

    static std::uint8_t compute(const void* data, std::size_t length);
    static std::uint8_t compute(const std::vector<std::uint8_t>& data);
    static std::uint8_t compute(const BitIO& bits);

private:
    static constexpr std::uint8_t polyVal = 0x1D; // / polynomial for CRC8; 0x11D & 0xFF = 0x1D
    void updateBit(bool bit); //FAC CRC input isn't always byte aligned 
    static constexpr std::uint8_t initVal = 0xFF; // 0x00 or 0xFF?
    std::uint8_t m_crc = initVal;

};
