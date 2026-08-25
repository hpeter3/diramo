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

#pragma once

#include <cstdint>
#include <vector>

namespace diramo {

class MSCDataGroupEncoder {
public:
    // Encode one complete MOT object into MSC data groups.
    //
    // The first group contains the MOT header.
    // Subsequent groups contain the MOT body in 1013-byte segments.
    //
    // tid is the MOT transport ID / object ID.
    // continuityIndex is the initial MSC-DG continuity index.
    static std::vector<std::vector<std::uint8_t>>
    encodeMOT(const std::vector<std::uint8_t>& motHeader, const std::vector<std::uint8_t>& motBody, std::uint16_t tid, std::uint8_t continuityIndex = 0);
};

}