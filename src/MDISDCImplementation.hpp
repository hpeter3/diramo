/*
 * MDISDCImplementation.hpp
 * Author: Peter Adam Homolya
 * Purpose: SDC implementation for ETSI TS 102 820 (robm, sdci and sdc_ TAGs)
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once
#include "../inc/SDC.hpp"
#include "../inc/TAGitems.hpp"

namespace diramo {
    struct robmTAG {static TAG build(SDC::RobustnessMode robustnessMode);};
    struct sdciTAG {static TAG build(const MultiplexDescription& multiplexDescription);};
    struct sdc_TAG {static TAG build(SDC sdc);};
}
