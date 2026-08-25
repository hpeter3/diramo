/*
 * MSCCapacity.hpp
 * Author: Peter Adam Homolya
 * Purpose: DRM MSC code rate according to:
 * Code rate calculation according to ETSI ES 201 980, 
 * ETSI TS 102 349 
 * and https://scdn.rohde-schwarz.com/ur/pws/dl_downloads/pdm/cl_manuals/user_manual/1179_2760_01/SMCVB_KV11_DRM_Waveforms_UserManual_en_04.pdf
 *
 * SPDX-License-Identifier: <TODO>
*/

#include "MSCCapacity.hpp"
#include <stdexcept>

namespace diramo {
namespace {
struct CapacityEntry {
    std::uint32_t inputBitsPerFrame;
    double codeRate;
};

CapacityEntry lookupModeABCD(SDC::RobustnessMode robustnessMode, SDC::SpectrumOccupancy spectrumOccupancy, MSCModulation mscModulation, std::uint8_t protectionLevel) {
    // ETSI ES 201 980 V4.2.1 Annex J

    // TODO: finish + edge cases
    if(protectionLevel > 3)
        throw std::invalid_argument("Invalid protection level");
    
    //static constexpr std::uint32_t mode A64[][] = {};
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
