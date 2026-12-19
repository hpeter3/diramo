/*
 * Mux.cpp
 * Author: Peter Adam Homolya
 * Purpose: Implementing the DRM multiplex
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

/*
the chain would look like something like this:

FAC call:
    - FAC gets config from JSON via a Configurator
    - FACImplementation
        - FAC repetition pattern (A1A1.....)
        - FAC encode()
            - encodeChannel()
            - encodeService()
            - calculate CRC8
            - append CRC8 to bitstream

SDC call:
    - SDC gets config from JSON via a Configurator
    - TODO expand

MSC call:
    - TODO EXPAND!


handle reconfigurations

Frame and SuperFrame creator
    - FAC, SDC, MSC calls (SDC only in SuperFrame)

send out Frame (check if it's time to send a SuperFrame or a Frame)

each SuperFrame contains 3 Frames
    - FAC always present
    - SDC only in the first frame ( if framecount % 3 == 0, superFrame creator should be called here)
    - MSC always present

*/


#include "Mux.hpp"
#include <stdexcept>
namespace diramo {


TAG Mux::buildFacTag() const {

    /*
     * FACImplementation::encode() returns:
     *
     * mode A-D: 72 bits
     * E:   116 bits
     *
     * The fac_ TAG requires:
     *
     * A-D: 72 bits
     * E:   120 bits, including 4 alignment bits.
     */



    BitIO facBits = FACImplementation::encode(config.fac);
    const bool modeE = config.fac.channel.robustnessMode == FAC::RobustnessMode::E;

    if(facBits.bitSize() != (modeE ? 116U : 72U))
        throw std::runtime_error("Mux::buildFacTag: invalid FAC bit length");

    if(modeE)
        facBits.writeBits(0, 4); // append 4 bits of 0 for mode E

    if(facBits.bitSize() != (modeE ? 120U : 72U))
        throw std::runtime_error("Mux::buildFacTag: invalid FAC bit length");

    return TAG{"fac_", facBits.data()};
}

// might be the wrong place tbh, DCPLayer?
TAGitems Mux::buildFrame(std::size_t frameIndex) const {
    TAGitems frame;

    // FAC
    frame.push_back(buildFacTag());

    /*
    THIS IS A MOCK! TODO!
    // SDC
    if(frameIndex % 3 == 0) {
        frame.push_back(buildSdcTag(frameIndex));
    }

    // MSC
    std::vector<TAG> mscTags = buildMscTags();
    frame.insert(frame.end(), mscTags.begin(), mscTags.end());
    */
    return frame;

}


}
