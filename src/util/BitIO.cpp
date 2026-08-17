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
/*
Huge TODO:
I honestly think this *might* be a mess
the older and slower version was much simpler to understand



*/

/*void BitIO::writeBits(std::uint64_t value, unsigned bitCount){
    // technically bitcount > 64 IS UB
    // but maybe bitcount == 64 as well? unsure
    // basically: When bitCount == 64, the mask is simply ~0ULL
    // TODO: verify if this happens if bitcount is 64
    if (bitCount > 64)
        throw std::invalid_argument("BitIO: bitCount > 64");

    if (bitCount == 0)
        return;

    //if (bitCount == 64)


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

        buffer.push_back(currentByte); //!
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

*/


/*
the long and complex version:
real    0m0.130s
user    0m0.129s
sys     0m0.000s

vs. 

this simple version:
real    0m0.356s
user    0m0.355s
sys     0m0.000s

with test_BitIO_perf.cpp test

I think this version is much easier to understand
even if it's slower

Pros:
- no UB
- simpler
- easy to maintain

Cons:
-slower
- static_cast<unsigned int> part can be iffy
*/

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
