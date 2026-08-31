#pragma once

#include <cstdint>
#include <vector>

namespace diramo {

class MSCPacketEncoder {
public:
    /* Encode one MSC data group as a DRM packet-mode data unit.
    *
    * packetLength = number of bytes in the DRM packet data field.
    *
    * packetId and continuityIndex are taken from the packet-mode
    * stream configuration/state.
    *
    * The returned vector contains complete DRM packets:
    *
    *   [header][data][CRC16]
    *
    */

    static std::vector<std::vector<std::uint8_t>>
    encodeDataUnit(const std::vector<std::uint8_t>& dataUnit, std::uint8_t packetId, std::uint8_t& continuityIndex, std::uint8_t packetLength);
};

}