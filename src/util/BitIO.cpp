/*
* BitIO.cpp
* Author: Peter Adam Homolya
* Purpose: Helper for various bit operations like writing  multiple bits/bytes or reading
* NOTE: the writeBit and similar might be dead code at this point, but I'll keep them for now...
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
        // LSB vs MSB confusion, please understand :^)
    // SDC.hpp relies on things like this:
    /*
        struct Layout {
            static constexpr LayoutHelper ShortId{42, 2};
            static constexpr LayoutHelper RFA{40, 2};
            static constexpr LayoutHelper LanguageCode{16, 24};
            static constexpr LayoutHelper CountryCode{0, 16};
        };
    */
    // bit 43-42 -> ShortId
    // bit 41-40 -> RFA 
    // etc.

    //unsigned shift = totalBits - layout.offset - layout.length;
    //tval |= (value & bitmask(layout.length)) << shift;

}

std::uint64_t BitIO::getField(std::uint64_t sourceval, unsigned totalBits, LayoutHelper layout) {
    if(layout.length == 0)
        return 0;

    if(layout.offset + layout.length > totalBits)
        throw std::out_of_range("BitIO: getField: layout exceeds totalBits");

    // same confusion here...
    return (sourceval >> layout.offset) & bitmask(layout.length);
    //unsigned shift = totalBits - layout.offset - layout.length;
    //return (sourceval >> shift) & bitmask(layout.length);
}


/*
void BitIO::writeField(std::uint64_t value, unsigned bitCount) {
    writeBits(value, bitCount);
}*/