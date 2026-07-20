#include "DCPLayer.hpp"
#include "util/BitIO.hpp"
#include "util/CRC16.h"


void DCPLayer::AFPacketGenerator(std::vector<uint8_t>& outval, const std::vector<std::string>& TAGitems, std::uint16_t SEQ) {
    BitIO valueBuffer, payloadBuffer;

    /* 
        payloadbuffer
        
        append TAGitems to payloadBuffer
        
        calculate LEN goes here


        std::uint32_t LEN = payloadBuffer.size();
    */



    valueBuffer.writeBytes("AF");     // SYNC (ASCII "AF")
    //valueBuffer.writeBits(LEN, 32); // length of the payload
    valueBuffer.writeBits(SEQ, 16);   // sequence number
    //valueBuffer.writeBits(0, 1);    // CRC flag

    std::uint8_t AR = 0; //AR: AF protocol Revision - a field combining the CF, MAJ and MIN fields.
    BitIO::setField(AR, {7, 1}, 1u); // CRC flag <-- should be a conditional
    BitIO::setField(AR, {4, 3}, 1u); // MAJ = 10
    BitIO::setField(AR, {0, 4}, 0u); // MIN = 00
    valueBuffer.writeByte(AR); 
    valueBuffer.writeBytes("T");      // Protocol Type (Always "T")
    //valueBuffer.writeBytes(payloadBuffer); // LEN bytes of payload
    CCRC16 crc;
    std::uint16_t crcValue = crc.compute(valueBuffer.data());
    //valueBuffer.writeBits(crcValue, 16); // CRC16
}