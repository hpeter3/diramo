/*
* CRC16.h
* Author: Peter Adam Homolya
* Purpose: Implementing CRC16-CCIT (ETSI ES 201 980 V4.3.1 Annex D)
* SPDX-License-Identifier: <TODO>
*/
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

class CCRC16 {
public:
  /*CCRC16() {
    reset();
  }*/
  CCRC16() = default;
  void reset();
  void update(uint8_t byte);
  void update(const void* data, std::size_t length);
  
  void operator()(uint8_t byte) {
    update(byte);
  }

  void operator()(const void* data, std::size_t length) {
    update(data, length);
  }
  
  uint16_t value() const {
    /*
    * We need inversion
    * ETSI ES 201 980 V4.3.1 Annex D
    * Following the shift after applying the last bit (LSb) of the data block to the input, the
    * shift register contains the CRC word which is then read out. Data and CRC word are transmitted with MSb first. The
    * CRC shall be inverted (1's complement) prior to transmission
    */
    return static_cast<uint16_t>(~m_crc);
  }
  
  explicit operator uint16_t() const {
    return static_cast<uint16_t>(~m_crc);
  }
  
  //just in case we need it
  uint16_t no_inversion() const {
    return m_crc;
  }
  
  static uint16_t compute(const void* data, std::size_t length);
  static uint16_t compute(const std::vector<uint8_t> &data);

  private:
  //static constexpr uint16_t polyVal = 0x1021;
  static constexpr uint16_t initVal = 0xFFFF;
  uint16_t m_crc = initVal;
};
