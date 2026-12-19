/*
 * MSCCapacity.hpp
 * Author: Peter Adam Homolya
 * Purpose: DRM MSC code rate calculation
 * Code rate calculation according to:
 * ETSI ES 201 980 V4.3.1 7.7 ,
 * ETSI ES 201 980 V4.3.1 Annex J,
 * ETSI TS 102 349 
 * and https://scdn.rohde-schwarz.com/ur/pws/dl_downloads/pdm/cl_manuals/user_manual/1179_2760_01/SMCVB_KV11_DRM_Waveforms_UserManual_en_04.pdf
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
*/


/**
 * Get "Number of MSC cells per multiplex frame NMUX" numbers into an array (table 41-45)
 * 
 * 
 */

#include "MSCCapacity.hpp"
#include <stdexcept>
#include <array>
#include <cstdint>

namespace diramo {
namespace {
struct CapacityEntry {
    std::uint32_t inputBitsPerFrame;
    double codeRate; // maybe not double?
};
constexpr std::size_t NUM_SPECTRUM_OCCUPANCY = 6;
constexpr std::uint32_t INVALID_BITS = 0;

// vscode suggested std::arrays instead of C-style arrays
// ETSI ES 201 980 V4.3.1 Annex J, Table J.1
// static?
constexpr std::array<std::array<std::uint32_t, 6>, 4> modeA64 = 
{{
    {{ 3757, 4248,  7878,  8857, 16374, 18336 }},
    {{ 4509, 5096,  9450, 10628, 19646, 21998 }},
    {{ 5322, 6018, 11157, 12547, 23193, 25976 }},
    {{ 5898, 6664, 12364, 13908, 25704, 28788 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 2> modeA16 =
{{
    {{ 2505,  2832,  5250,  5904, 10914, 12222 }},
    {{ 3131,  3540,  6565,  7381, 13645, 15280 }}
}};


constexpr std::array<std::array<std::uint32_t, 6>, 4> modeB64 =
{{
    {{ 2880, 3312, 6133,  6991, 12727, 14304 }},
    {{ 3456, 3972, 7361,  8390, 15272, 17162 }},
    {{ 4080, 4692, 8688,  9900, 18026, 20264 }},
    {{ 4520, 5196, 9630, 10980, 19980, 22456 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 2> modeB16 =
{{
    {{ 1920, 2208, 4089, 4662,  8484,  9534 }},
    {{ 2400, 2760, 5111, 5826, 10606, 11920 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 4> modeC64 =
{{
    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS,  5514,
       INVALID_BITS, 11581 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS,  6615,
       INVALID_BITS, 13898 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS,  7808,
       INVALID_BITS, 16406 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS,  8654,
       INVALID_BITS, 18188 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 2> modeC16 =
{{
    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 3675,
       INVALID_BITS, 7722 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 4595,
       INVALID_BITS, 9651 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 4> modeD64 =
{{
    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 3660,
       INVALID_BITS, 7800 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 4391,
       INVALID_BITS, 9359 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 5185,
       INVALID_BITS, 11050 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 5746,
       INVALID_BITS, 12242 }}
}};

constexpr std::array<std::array<std::uint32_t, 6>, 2> modeD16 =
{{
    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 2439,
       INVALID_BITS, 5199 }},

    {{ INVALID_BITS, INVALID_BITS, INVALID_BITS, 3050,
       INVALID_BITS, 6500 }}
}};

constexpr std::array<std::uint32_t, 4> modeE16 =
{{
    9938,
    12243,
    14907,
    18635
}};

constexpr std::array<std::uint32_t, 4> modeE4 =
{{
    3727,
    4969,
    5962,
    7454
}};

constexpr std::array<double, 4> rates64 =
{{
    0.50,
    0.60,
    0.71,
    0.78
}};

constexpr std::array<double, 2> rates16ABCD =
{{
    0.50,
    0.62
}};

constexpr std::array<double, 4> rates16E =
{{
    0.33,
    0.41,
    0.50,
    0.62
}};

constexpr std::array<double, 4> rates4E =
{{
    0.25,
    0.33,
    0.40,
    0.50
}};

CapacityEntry lookupModeABCD(SDC::RobustnessMode robustnessMode, SDC::SpectrumOccupancy spectrumOccupancy, MSCModulation mscModulation, std::uint8_t protectionLevel) {
    // ETSI ES 201 980 V4.2.1 Annex J

    // TODO: finish + edge cases
    if(protectionLevel > 3)
        throw std::invalid_argument("Invalid protection level");
    
   // static constexpr std::uint32_t mode A64[][] = {};
    //static constexpr std::uint32_t mode B64[][] = {};
    //static constexpr std::uint32_t mode C64[][] = {};
    //static constexpr std::uint32_t mode D64[][] = {};

    //static constexpr std::uint32_t mode A16[][] = {};
    //static constexpr std::uint32_t mode B16[][] = {};
    //static constexpr std::uint32_t mode C16[][] = {};
    //static constexpr std::uint32_t mode D16[][] = {};

    //  const auto occupancy = static_cast<std::uint8_t>(spectrumOccupancy);

    std::uint32_t bits = 0;



    double codeRate = 0.0;

    // if mod == something

    //TODO
    static constexpr double rates[2] = {0.50, 0.62};

    //codeRate = rates[protectionLevel];
    return {bits, codeRate};
}

}
MSCCapacity calculateMSCCapacity(SDC::RobustnessMode robustnessMode, SDC::SpectrumOccupancy spectrumOccupancy, MSCModulation mscModulation, std::uint8_t protectionLevel){
    //return lookupModeABCD(robustnessMode,spectrumOccupancy,mscModulation,protectionLevel);

    const CapacityEntry entry = lookupModeABCD(robustnessMode,spectrumOccupancy,mscModulation,protectionLevel);
    return {entry.inputBitsPerFrame, entry.inputBitsPerFrame / 8, entry.codeRate};
}

}// namespace diramo
