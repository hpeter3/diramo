/*
 * DCPLayer.cpp
 * Author: Peter Adam Homolya
 * Purpose: Implementing DCP and AF (ETSI TS 102 820 and ETSI TS 102 821)
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "DCPLayer.hpp"
#include "util/BitIO.hpp"
//#include "util/CRC16.h"
#include <boost/crc.hpp>

// basically the AF layer is below the TAG layer
// ETSI TS 102 820 V4.1.1 page 10 Figure 1
// so we need to handle TAG items here


void DCPLayer::AFPacketGenerator(std::vector<uint8_t>& outval, const diramo::TAGitems& TAGitems, std::uint16_t SEQ) {
    BitIO payloadBuffer;

    // ETSI TS 102 820 V4.1.1 states
    // TAG name | TAG length | TAG value
    for (const auto& tag : TAGitems) {
        payloadBuffer.writeBytes(tag.name);

        //const std::uint32_t dataLength = static_cast<std::uint32_t>(tag.data.size());
        const std::uint32_t dataLength = static_cast<std::uint32_t>(tag.data.size() * 8);
        payloadBuffer.writeBits(dataLength, 32); // write the length of the data

        payloadBuffer.writeBytes(tag.data);
    }

    const std::uint32_t LEN = static_cast<std::uint32_t>(payloadBuffer.size());
    BitIO valueBuffer;
    
    valueBuffer.writeBytes("AF");     // SYNC (ASCII "AF")
    valueBuffer.writeBits(LEN, 32); // length of the payload
    valueBuffer.writeBits(SEQ, 16);   // sequence number
    //valueBuffer.writeBits(0, 1);    // CRC flag

    std::uint8_t AR = 0; //AR: AF protocol Revision - a field combining the CF, MAJ and MIN fields.
    BitIO::setField(AR, {7, 1}, 1u); // CRC flag <-- should be a conditional
    BitIO::setField(AR, {4, 3}, 1u); // MAJ = 10
    BitIO::setField(AR, {0, 4}, 0u); // MIN = 00
    valueBuffer.writeByte(AR); 
    valueBuffer.writeBytes("T");      // Protocol Type (Always "T")
    valueBuffer.writeBytes(payloadBuffer); // LEN bytes of payload
    /*CCRC16 crc;
    std::uint16_t crcValue = crc.compute(valueBuffer.data());
    valueBuffer.writeBits(crcValue, 16); // CRC16*/
    using CRC16boost = boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;
    CRC16boost crc;
    crc.process_bytes(valueBuffer.data().data(), valueBuffer.size());
    //crc.process_bytes(valueBuffer.data(), valueBuffer.size());

    const std::uint16_t crcValue = crc.checksum();
    valueBuffer.writeBits(crcValue, 16); // CRC16
    outval = valueBuffer.data();
}
