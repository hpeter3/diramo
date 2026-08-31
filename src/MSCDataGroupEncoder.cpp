/*
 * MOT SlideShow implementation related code
 *
 * Protocol implementation heavily inspired by:
 *   Open Digital Radio ODR-PadEnc
 *   https://github.com/Opendigitalradio/ODR-PadEnc
 *
 * ODR-PadEnc is licensed under the GNU General Public License v3 or later.
 * TODO: NOTICE/THIRD-PARTY-NOTICES file for documenting this
*/

#include "MSCDataGroupEncoder.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>
#include <boost/crc.hpp>


namespace diramo {

namespace {

constexpr std::size_t MAX_SEGMENT_LENGTH = 1013;

constexpr std::uint8_t DG_TYPE_MOT_HEADER = 3;
constexpr std::uint8_t DG_TYPE_MOT_BODY   = 4;

constexpr std::uint8_t EXT_FLAG = 0;
constexpr std::uint8_t CRC_FLAG = 1;
constexpr std::uint8_t SEG_FLAG = 1;
constexpr std::uint8_t ACC_FLAG = 1;

constexpr std::uint8_t RFA = 0;
constexpr std::uint8_t TID_FLAG = 1;
constexpr std::uint8_t LEN_ID   = 2;
constexpr std::uint8_t RCOUNT = 0;

std::uint8_t nextContinuityIndex(std::uint8_t value) {
    return static_cast<std::uint8_t>((value + 1U) & 0x0FU);
}


std::uint16_t calculateCRC(const std::uint8_t* data, std::size_t size) {
    using CRC16boost =
    boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;
    CRC16boost crc;
    crc.process_bytes(data, size);
    return crc.checksum();
}

// would be too many parameters in 1 line :) 
std::vector<std::uint8_t> makeDataGroup(
    std::uint8_t dgType,
    std::uint8_t continuityIndex,
    std::uint16_t segmentNumber,
    bool lastSegment,
    std::uint16_t tid,
    const std::uint8_t* segmentData,
    std::size_t segmentLength) {
    if (dgType > 0x0FU)
        throw std::invalid_argument("MSCDataGroupEncoder: invalid data group type");

    if (continuityIndex > 0x0FU)
        throw std::invalid_argument("MSCDataGroupEncoder: continuity index exceeds 4 bits");

    if (segmentNumber > 0x7FFFU)
        throw std::invalid_argument("MSCDataGroupEncoder: segment number exceeds 15 bits");

    if (segmentLength > 0x1FFFU)
        throw std::invalid_argument("MSCDataGroupEncoder: segment length exceeds 13 bits");

    /*
     * ODR-PadEnc creates:
     *
     *   9 byte MSC-DG header
     *   segment data
     *   2 byte CRC
     *
     * See packMscDG().
     */
    std::vector<std::uint8_t> group(
        9 + segmentLength + 2,
        0x00);

    // Byte 0:
    //
    // bit 7: extension flag
    // bit 6: CRC flag
    // bit 5: segmentation flag
    // bit 4: user access flag
    // bits 3..0: data group type
    group[0] = static_cast<std::uint8_t>(
            (EXT_FLAG << 7) |
            (CRC_FLAG << 6) |
            (SEG_FLAG << 5) |
            (ACC_FLAG << 4) |
            dgType);

    // Byte 1:
    //
    // upper nibble = continuity index
    // lower nibble = repetition index
    group[1] = static_cast<std::uint8_t>((continuityIndex << 4));

    // Byte 2:
    //
    // bit 7 = last segment
    // bits 6..0 = high 7 bits of segment number
    group[2] = static_cast<std::uint8_t>((lastSegment ? 0x80U : 0x00U) | ((segmentNumber >> 8) & 0x7FU));

    // Byte 3:
    //
    // low 8 bits of segment number
    group[3] = static_cast<std::uint8_t>(segmentNumber & 0xFFU);

    // Byte 4:
    //
    // RFA      = 3 bits
    // TID flag = 1 bit
    // LEN_ID   = 4 bits
    group[4] = static_cast<std::uint8_t>((RFA << 5) | (TID_FLAG << 4) | LEN_ID);

    // Byte 5-6: TID
    group[5] = static_cast<std::uint8_t>((tid >> 8) & 0xFFU);

    group[6] = static_cast<std::uint8_t>(tid & 0xFFU);

    // Byte 7:
    //
    // repetition count = 0
    // segment length high 5 bits
    group[7] = static_cast<std::uint8_t>((RCOUNT << 5) | ((segmentLength >> 8) & 0x1FU));

    // Byte 8:
    //
    // segment length low 8 bits
    group[8] = static_cast<std::uint8_t>(segmentLength & 0xFFU);

    // Payload.
    for (std::size_t i = 0; i < segmentLength; ++i)
        group[9 + i] = segmentData[i];

    /*
     * CRC covers the complete MSC data group before the CRC itself.
     */
    const std::uint16_t crc = calculateCRC(group.data(), 9 + segmentLength);

    group[9 + segmentLength] = static_cast<std::uint8_t>((crc >> 8) & 0xFFU);

    group[10 + segmentLength] = static_cast<std::uint8_t>(crc & 0xFFU);

    return group;
}

}


std::vector<std::vector<std::uint8_t>>
MSCDataGroupEncoder::encodeMOT(const std::vector<std::uint8_t>& motHeader, const std::vector<std::uint8_t>& motBody, std::uint16_t tid, std::uint8_t continuityIndex) {
    if (motHeader.empty())
        throw std::invalid_argument("MSCDataGroupEncoder: MOT header is empty");

    if (continuityIndex > 0x0FU)
        throw std::invalid_argument("MSCDataGroupEncoder: continuity index exceeds 4 bits");

    std::vector<std::vector<std::uint8_t>> result;

    /*
     * MOT Header = one data group, DG type 3.
     *
     * ODR-PadEnc does not segment the MOT header here.
     */
    result.push_back(
        makeDataGroup(
            DG_TYPE_MOT_HEADER,
            continuityIndex,
            0,
            true,
            tid,
            motHeader.data(),
            motHeader.size()));

    continuityIndex = nextContinuityIndex(continuityIndex);

    /*
     * MOT body.
     *
     * Split into 1013-byte segments, as ODR-PadEnc does.
     */
    const std::size_t segmentCount =
        (motBody.size() + MAX_SEGMENT_LENGTH - 1) /
        MAX_SEGMENT_LENGTH;

    for (std::size_t segment = 0;
         segment < segmentCount;
         ++segment) {

        const std::size_t offset =
            segment * MAX_SEGMENT_LENGTH;

        const std::size_t remaining = motBody.size() - offset;

        const std::size_t length = remaining < MAX_SEGMENT_LENGTH ? remaining : MAX_SEGMENT_LENGTH;

        const bool last = segment == segmentCount - 1;

        result.push_back( makeDataGroup(DG_TYPE_MOT_BODY, continuityIndex, static_cast<std::uint16_t>(segment), last, tid, motBody.data() + offset, length));

        continuityIndex = nextContinuityIndex(continuityIndex);
    }

    return result;
}

}
