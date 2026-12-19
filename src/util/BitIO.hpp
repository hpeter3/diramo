/*
* BitIO.hpp
* Author: Peter Adam Homolya
* Purpose: Helper for various bit operations like writing  multiple bits/bytes or reading
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

//#include <string>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <string_view>
#include <type_traits>
#include <stdexcept>
#include <concepts>
#include "LayoutHelper.hpp"



class BitIO {
public:
    BitIO() = default;
    //explicit BitIO(const std::vector<std::uint8_t>& data) : buffer(data){}
    
    explicit BitIO(const std::vector<std::uint8_t>& data);
    //BitIO(const BitIO& other);

    void writeBit(bool bit);

    // Write "stream" like
    void writeBits(std::uint64_t value, unsigned bitCount);
    void writeBits(const BitIO& data);
    void writeByte(std::uint8_t value);
    //void writeBytes(const std::string& data); // might not be needed if we use string_view
    void writeBytes(std::string_view data);
    void writeBytes(const std::vector<std::uint8_t>& data);
    void writeBytes(const char* data, std::size_t byteCount);  
    void writeBytes(const BitIO& data); // for DCPLayer
    //TODO: Read
    // signed read?
    // templates?

    // setField template, since we need more than just uint64_t
    // should work
    template<std::unsigned_integral T, std::unsigned_integral U>
    static void setField(T& value, LayoutHelper layout, U fieldValue){
        constexpr unsigned totalBits = sizeof(T) * 8;

        if (layout.offset + layout.length > totalBits)
            throw std::out_of_range("BitIO::setField: layout exceeds type width");

        if (layout.length == 0)
            return;

        //const T mask = (layout.length == totalBits) ? ~T{0} : static_cast<T>((T{1} << layout.length) - 1);
        // -Wconversion
        // change getField too?
        const T mask = (layout.length == totalBits) ? static_cast<T>(~T{0}) : static_cast<T>((T{1} << layout.length) - 1);

        const T field = static_cast<T>(fieldValue);
        
        if (static_cast<U>(field) != fieldValue || (field & ~mask) != 0)
            throw std::out_of_range("BitIO::setField: value does not fit");

        //value &= ~(mask << layout.offset);
        //value |= (fieldValue & mask) << layout.offset;
        value = static_cast<T>(value & static_cast<T>(~(mask << layout.offset)));
        value = static_cast<T>(value | static_cast<T>((field & mask) << layout.offset));
    }

    // getField template
    template<std::unsigned_integral T>
    static T getField(T sourceval, LayoutHelper layout) {
        //static_assert(std::is_unsigned_v<T>, "getField requires an unsigned integer type");

        constexpr unsigned totalBits = sizeof(T) * 8;

        if (layout.offset + layout.length > totalBits)
            throw std::out_of_range("BitIO::getField: layout exceeds type width");

        if (layout.length == 0)
            return 0;

        const T mask = (layout.length == totalBits)? ~T{0} : (T{1} << layout.length) - 1;
        return (sourceval >> layout.offset) & mask;
    }

    void clear();
    const std::vector<std::uint8_t>& data() const noexcept;

    std::size_t size() const { 
        return buffer.size(); 
    }

    // for FAC CRC (maybe more in the future) 
    std::size_t bitSize() const {
        return buffer.size() * 8 + bitsUsed;
    }

    bool getBit(std::size_t index) const {
        if (index >= bitSize()) {
            throw std::out_of_range("BitIO::getBit: index exceeds buffer size");
        }

        const std::size_t byteIndex = index / 8;
        const std::size_t bitIndex = static_cast<unsigned>(7 - (index % 8));

        if (byteIndex < buffer.size()) {
            //return (buffer[byteIndex] >> bitIndex) & 1U;
            // -Wsign-conversion
            return ((static_cast<unsigned>(buffer[byteIndex]) >> bitIndex) & 1U) != 0;
        } else {
            //return (currentByte >> bitIndex) & 1U; // OLD
            
            //const unsigned currentBit = static_cast<unsigned>(bitsUsed - (index % 8));
            // potential bug if -1 is missing
            // related to: void BitIO::writeBytes(const BitIO& data) fixed bug in BitIO.cpp
            const unsigned currentBit = static_cast<unsigned>(bitsUsed - 1 - (index % 8));
            //return (currentByte >> currentBit) & 1U; //
            return ((static_cast<unsigned>(currentByte) >> currentBit) & 1U) != 0;
        }
    }
    template<typename T>
    void forEachBit(T function) const {
        for (std::size_t i = 0; i < bitSize(); ++i)
            function(getBit(i));
    }

private:
    std::vector<std::uint8_t> buffer;
    std::uint8_t currentByte = 0;
    unsigned bitsUsed        = 0; 

    // thanks VScode :^)
    static constexpr std::uint64_t bitmask(unsigned bits) {
        if(bits == 0)
            return 0;
        
        if(bits == 64)
            return UINT64_MAX;

        return (1ULL << bits) - 1;
    }
};

