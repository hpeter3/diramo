/*
* BitIO.cpp
* Author: Peter Adam Homolya
* Purpose: Helper for various bit operations like writing  multiple bits/bytes or reading
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "BitIO.hpp"
#include <stdexcept>
#include <string_view>

void BitIO::clear() {
    buffer.clear();
    currentByte = 0;
    bitsUsed    = 0;
}

const std::vector<std::uint8_t>& BitIO::data() const noexcept {
    return buffer;
}


void BitIO::writeBit(bool bit) {
    // unsigned int cast for: -Wsign-conversion
    currentByte = static_cast<std::uint8_t>((static_cast<unsigned int>(currentByte) << 1) | (bit ? 1U : 0U));
    
    if (++bitsUsed == 8) {
        buffer.push_back(currentByte);
        currentByte = 0;
        bitsUsed = 0;
    }
}

void BitIO::writeBits(std::uint64_t value, unsigned bitCount) {
    if (bitCount > 64) {
        throw std::invalid_argument("BitIO: bitCount > 64");
    }

    // Write from MSB to LSB
    while (bitCount > 0) {
        --bitCount;
        writeBit(static_cast<bool>((value >> bitCount) & 1ULL));
    }
}

// TODO: verify
void BitIO::writeBits(const BitIO& data) {
    for (std::size_t i = 0; i < data.bitSize(); ++i) {
        writeBit(data.getBit(i));
    }
}

void BitIO::writeByte(std::uint8_t value) {
    if (bitsUsed == 0) {
        buffer.push_back(value);
    } else {
        writeBits(value, 8);
    }
}


void BitIO::writeBytes(const std::vector<std::uint8_t>& data) {
    if (bitsUsed == 0) {
        buffer.insert(buffer.end(), data.begin(), data.end());
    } else {
        for (auto byte : data)
            writeBits(byte, 8); // cast?
    }
}


void BitIO::writeBytes(std::string_view data) {
    //maybe buffer.reserve() with data and buffer size?
    if (bitsUsed == 0) {
        for (char c : data)
            buffer.push_back(static_cast<std::uint8_t>(c));
    } else {
        for (char c : data)
            writeBits(static_cast<std::uint8_t>(c), 8);
    }
}

// TODO: verify
void BitIO::writeBytes(const BitIO& data) {
    //writeBytes(data.buffer);
    // A BitIO is not necessarily byte-aligned
    // practical issue with the previous one:
    // Last character of the country and the label was missing + Dream showed a yellow "LED" on SDC instead of green :D
    writeBits(data);
}

//TODO: Read (signed as well!)
