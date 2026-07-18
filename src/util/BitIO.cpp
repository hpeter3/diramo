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

void BitIO::writeBits(std::uint64_t value, unsigned bitCount){
    // technically bitcount > 64 IS UB
    // but maybe bitcount == 64 as well? unsure
    // basically: When bitCount == 64, the mask is simply ~0ULL
    // TODO: verify if this happens if bitcount is 64
    if (bitCount > 64)
        throw std::invalid_argument("BitIO: bitCount > 64");

    if (bitCount == 0)
        return;

    if (bitCount == 64)


    // Everything fits into the current byte.
    if ((8U - bitsUsed) >= bitCount) {
        const std::uint8_t mask = static_cast<std::uint8_t>((1ULL << bitCount) - 1);
        const std::uint8_t bits = static_cast<std::uint8_t>(value & mask);

        bitsUsed += static_cast<std::uint8_t>(bitCount);
        //currentByte |= bits << (8U - bitsUsed);
        currentByte |= static_cast<std::uint8_t>(bits << (8U - bitsUsed));

        if (bitsUsed == 8) {
            buffer.push_back(currentByte);
            currentByte = 0;
            bitsUsed = 0;
        }
        return;
    }

    // Fill the partially written byte first.
    if (bitsUsed > 0) {
        const unsigned leadingBits = 8U - bitsUsed;

        const std::uint8_t mask = static_cast<std::uint8_t>((1U << leadingBits) - 1);
        const std::uint8_t bits = static_cast<std::uint8_t>((value >> (bitCount - leadingBits)) & mask);
        currentByte |= bits;
        bitCount -= leadingBits;

        buffer.push_back(currentByte);
        currentByte = 0;
        bitsUsed = 0;
    }

    //complete bytes!
    while (bitCount >= 8) {
        buffer.push_back(
            static_cast<std::uint8_t>((value >> (bitCount - 8)) & 0xFF));

        bitCount -= 8;
    }

    // Store any remaining bits.
    if (bitCount > 0) {
        bitsUsed = static_cast<std::uint8_t>(bitCount);
        currentByte = static_cast<std::uint8_t>((value & ((1ULL << bitCount) - 1)) << (8U - bitsUsed));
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

// thanks VScode once again :^) 
void BitIO::setField(std::uint64_t& tval, unsigned totalBits, LayoutHelper layout, std::uint64_t value) {
    if(layout.offset + layout.length > totalBits)
        throw std::out_of_range("BitIO: setField: layout exceeds totalBits");

    if (layout.length == 0)
        return;
    
    const std::uint64_t mask = bitmask(layout.length);

    // this is okay during devel / debug
    // should be removed later
    if ((value & ~mask) != 0)
        throw std::out_of_range("BitIO::setField: value does not fit into field");
    
    tval &= ~(mask << layout.offset);
    tval |= (value & mask) << layout.offset;

}

std::uint64_t BitIO::getField(std::uint64_t sourceval, unsigned totalBits, LayoutHelper layout) {
    if(layout.length == 0)
        return 0;

    if(layout.offset + layout.length > totalBits)
        throw std::out_of_range("BitIO: getField: layout exceeds totalBits");

    return (sourceval >> layout.offset) & bitmask(layout.length);
}

//TODO: Read (signed as well!)
