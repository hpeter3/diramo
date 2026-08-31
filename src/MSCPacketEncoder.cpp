#include "MSCPacketEncoder.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <boost/crc.hpp>

namespace diramo {

namespace {

std::uint16_t calculateCRC(const std::uint8_t* data, std::size_t size) {
    using CRC16boost = boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;
    CRC16boost crc;
    crc.process_bytes(data, size);
    return crc.checksum();
}

// too many parameters in 1 line :)
std::uint8_t makeHeader(
    bool first,
    bool last,
    std::uint8_t packetId,
    bool padded,
    std::uint8_t continuityIndex) {
    if (packetId > 3)
        throw std::invalid_argument("MSCPacketEncoder: packetId exceeds 2 bits");

    if (continuityIndex > 7)
        throw std::invalid_argument("MSCPacketEncoder: continuityIndex exceeds 3 bits");

    return static_cast<std::uint8_t>(
        (first ? 0x80U : 0x00U) |
        (last  ? 0x40U : 0x00U) |
        ((packetId & 0x03U) << 4) |
        (padded ? 0x08U : 0x00U) |
        (continuityIndex & 0x07U));
}

std::uint8_t nextContinuityIndex(std::uint8_t value) {
    return static_cast<std::uint8_t>((value + 1U) & 0x07U);
}

std::vector<std::uint8_t> makePacket(
    const std::vector<std::uint8_t>& payload,
    bool first,
    bool last,
    std::uint8_t packetId,
    bool padded,
    std::uint8_t continuityIndex) {
    const std::uint8_t header =
        makeHeader(first, last, packetId, padded, continuityIndex);

    std::vector<std::uint8_t> packet;
    packet.reserve(1 + payload.size() + 2);

    // Packet header
    packet.push_back(header);

    // Packet data field
    packet.insert(packet.end(), payload.begin(), payload.end());

    // CRC covers header + data
    const std::uint16_t crc = calculateCRC(packet.data(), packet.size());
    packet.push_back(static_cast<std::uint8_t>((crc >> 8) & 0xFFU));
    packet.push_back(static_cast<std::uint8_t>(crc & 0xFFU));

    return packet;
}


} // namespace

std::vector<std::vector<std::uint8_t>>
MSCPacketEncoder::encodeDataUnit(
    const std::vector<std::uint8_t>& dataUnit,
    std::uint8_t packetId,
    std::uint8_t& continuityIndex,
    std::uint8_t packetLength)
{
    if (dataUnit.empty())
        throw std::invalid_argument("MSCPacketEncoder: data unit must not be empty");

    if (packetLength == 0)
        throw std::invalid_argument("MSCPacketEncoder: packetLength must be greater than zero");

    if (packetId > 3)
        throw std::invalid_argument("MSCPacketEncoder: packetId exceeds 2 bits");

    if (continuityIndex > 7)
        throw std::invalid_argument("MSCPacketEncoder: continuityIndex exceeds 3 bits");

    std::vector<std::vector<std::uint8_t>> packets;

    std::size_t offset = 0;
    std::size_t packetIndex = 0;
while (offset < dataUnit.size()) {

    const std::size_t remaining = dataUnit.size() - offset;
    const bool last = remaining <= packetLength;
    const bool padded = last && remaining < packetLength;
    const std::size_t usefulBytes = padded ? remaining : packetLength;

    std::vector<std::uint8_t> payload;

    if (padded) {

        // First byte says how many useful bytes follow
        payload.push_back(static_cast<std::uint8_t>(usefulBytes));

        payload.insert(payload.end(), dataUnit.begin() + static_cast<std::ptrdiff_t>(offset), dataUnit.end());

        // Data field must always be packetLength bytes
        payload.resize(packetLength, 0x00);

    } else {

        payload.insert(
            payload.end(),
            dataUnit.begin() +  static_cast<std::ptrdiff_t>(offset),
            dataUnit.begin() + static_cast<std::ptrdiff_t>(offset + usefulBytes)
        );
    }

    packets.push_back(
        makePacket(
            payload,
            packetIndex == 0,
            last,
            packetId,
            padded,
            continuityIndex)
    );

    offset += usefulBytes;
    continuityIndex = nextContinuityIndex(continuityIndex);
    ++packetIndex;
}
    return packets;
}

} // namespace diramo