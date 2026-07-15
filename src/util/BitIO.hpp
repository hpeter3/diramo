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

class BitIO {
public:
    BitIO() = default;
    //explicit BitIO(const std::vector<std::uint8_t>& data) : buffer(data){}
    
    explicit BitIO(const std::vector<std::uint8_t>& data);
    //BitIO(const BitIO& other);



    //Write                             
    void writeBit(bool value); // bool since we only want 1 or 0                      
    void writeBits(std::uint64_t value, unsigned bitCount);
    void writeByte(std::uint8_t value);
    //void writeBytes(const std::string& data); // might not be needed if we use string_view
    void writeBytes(std::string_view data);
    void writeBytes(const std::vector<std::uint8_t>& data);
    void writeBytes(const char* data, std::size_t byteCount);  

    //TODO: Read
    // templates?
    
    void clear();
    const std::vector<std::uint8_t>& data() const noexcept;
private:
    std::vector<std::uint8_t> buffer;
    std::uint8_t currentByte = 0;
    unsigned bitsUsed        = 0; 
};

