/*
 * MOT SlideShow implementation.
 *
 * Protocol implementation heavily inspired by:
 *   Open Digital Radio ODR-PadEnc
 *   https://github.com/Opendigitalradio/ODR-PadEnc
 * https://sources.debian.org/src/odr-padenc/3.0.0-3/src/sls.cpp
 *
 * ODR-PadEnc is licensed under the GNU General Public License v3 or later.
 * TODO: NOTICE/THIRD-PARTY-NOTICES file for documenting this
*/

#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace diramo {

struct MOTObject {
    std::vector<std::uint8_t> header;
    std::vector<std::uint8_t> body;
};

class SlideShowEncoder {
public:
    static MOTObject encode(const std::string& filename);
};

}