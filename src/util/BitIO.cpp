/*
* BitIO.cpp
* Author: Peter Adam Homolya
* Purpose: Helper for various bit operations like writing  multiple bits/bytes or reading
* SPDX-License-Identifier: <TODO>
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

//Write
void BitIO::writeBit(bool value) {
    if(value)
        currentByte = static_cast<std::uint8_t>(currentByte | (1U << (7U - bitsUsed)));

    ++bitsUsed;

    if(bitsUsed == 8) {
        buffer.push_back(currentByte);
        currentByte = 0;
        bitsUsed    = 0;
    }
}

void BitIO::writeBits(std::uint64_t value, unsigned bitCount) {
    //TODO: optimize
    // this might not be efficient;
    // for example, a writeBits(value, 15) calls writeBit() 15 times
    // we could maybe write up to 8 bits  into the current byte
    if(bitCount > 64)
        throw std::invalid_argument("BitIO: bitCount > 64!!! Value is uint64_t");

    while (bitCount > 0) {
        --bitCount;
        writeBit(((value >> bitCount) & 1ULL) != 0); 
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
            writeByte(byte);
    }
}

/*
void BitIO::writeBytes(const std::string& data) {
    if (bitsUsed == 0) {
        buffer.insert(buffer.end(), data.begin(), data.end());
    } else {
        for (char c : data)
            writeByte(static_cast<std::uint8_t>(c));
    }
}
*/

void BitIO::writeBytes(std::string_view data) {
    //maybe buffer.reserve() with data and buffer size?
    if (bitsUsed == 0) {
        for (char c : data)
            buffer.push_back(static_cast<std::uint8_t>(c));
    } else {
        for (char c : data)
            writeByte(static_cast<std::uint8_t>(c));
    }
}

