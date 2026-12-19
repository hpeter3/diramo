/*
 * Mux.hpp
 * Author: Peter Adam Homolya
 * Purpose: Implementing the DRM multiplex
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "config/Configurator.hpp"
#include "inc/TAGitems.hpp"
#include "FACImplementation.hpp"
#include "MDISDCImplementation.hpp"
#include "SDCImplementation.hpp"


namespace diramo {

class Mux {
public:
    explicit Mux(DRMConfig config);

    // this might change
    TAGitems buildFrame(std::size_t frameIndex) const;
    std::array<TAGitems, 3> buildSuperFrame(std::size_t superFrameIndex) const;

private:
    TAG buildPtrTag() const;
    TAG buildDlfcTag(std::uint32_t logicalFrameCount) const;
    TAG buildFacTag() const;
    TAG buildRobmTag() const;
    TAG buildSdciTag() const;
    TAG buildSdcTag(std::size_t frameIndex) const;
    std::vector<TAG> buildMscTags() const;
    std::vector<std::uint8_t> buildSdcPayload() const;

    DRMConfig config;
};

}
