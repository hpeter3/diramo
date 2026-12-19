/*
 * MSCCapacity.hpp
 * Author: Peter Adam Homolya
 * Purpose: DRM MSC code rate according to:
 * Code rate calculation according to ETSI ES 201 980, 
 * ETSI TS 102 349 
 * and https://scdn.rohde-schwarz.com/ur/pws/dl_downloads/pdm/cl_manuals/user_manual/1179_2760_01/SMCVB_KV11_DRM_Waveforms_UserManual_en_04.pdf
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once
#include <cstdint>
#include "SDC.hpp"

namespace diramo {

struct MSCCapacity {
    std::uint32_t inputBitsPerFrame;
    std::uint32_t bytesPerFrame;
    double codeRate;
};

// QPSK (4-QAM): only if RMflag = 1, aka Mode E --> DRM+
enum class MSCModulation : std::uint8_t {
    QPSK = 0,
    QAM16 = 1,
    QAM64 = 2
};

/*
 * Calculate the MSC input capacity for one multiplex frame.
 *
 * The returned inputBitsPerFrame is the value L from
 * ETSI ES 201 980 Annex J.
 *
 * bytesPerFrame is floor(L / 8), because the MSC stream data
 * transported via the  str0-str3 TAGs is byte-aligned (or should be at least :P)
 *
 * protection level could be derived from config/ the SDC
 */
MSCCapacity calculateMSCCapacity(SDC::RobustnessMode robustnessMode, SDC::SpectrumOccupancy spectrumOccupancy, MSCModulation mscModulation, std::uint8_t protectionLevel);


} // namespace diramo
