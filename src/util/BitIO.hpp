/*
* BitIO.hpp
* Author: Peter Adam Homolya
* Purpose: Helper for various bit operations like writing  multiple bits/bytes or reading
* SPDX-License-Identifier: <TODO>
*/

#pragma once

//#include <string>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <string_view>
#include "LayoutHelper.hpp"



class BitIO {
public:
    BitIO() = default;
    //explicit BitIO(const std::vector<std::uint8_t>& data) : buffer(data){}
    
    explicit BitIO(const std::vector<std::uint8_t>& data);
    //BitIO(const BitIO& other);



    //Write "stream" like              
    void writeBit(bool value); // bool since we only want 1 or 0                      
    void writeBits(std::uint64_t value, unsigned bitCount);
    void writeByte(std::uint8_t value);
    //void writeBytes(const std::string& data); // might not be needed if we use string_view
    void writeBytes(std::string_view data);
    void writeBytes(const std::vector<std::uint8_t>& data);
    void writeBytes(const char* data, std::size_t byteCount);  


    // write as blocks/Fields
    static void setField(std::uint64_t& tval, unsigned totalBits, LayoutHelper layout, std::uint64_t value);
    static std::uint64_t getField(std::uint64_t sourceval, unsigned totalBits, LayoutHelper layout);
    //void writeField(std::uint64_t value, unsigned bitCount);


    //TODO: Read
    // signed read?
    // templates?
    
    void clear();
    const std::vector<std::uint8_t>& data() const noexcept;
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

