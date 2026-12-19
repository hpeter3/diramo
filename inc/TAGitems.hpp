/*
 * TAGitems.hpp
 * Author: Peter Adam Homolya
 * Purpose: helper for TAG items
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <string>
#include <cstdint>
#include <vector>
#include <utility> 

// usage could be: diramo::TAGitems MDIframe = {
//     {"*ptr", ptrData},
//     {"dlfc", dlfcData}}
//     {"str0", str0Data}, //MSC!!
//      etc
// easy to iterate I think

namespace diramo {
    struct TAG {
        std::string name;
        std::vector<std::uint8_t> data; // BitIO instead of this?

        // constructor for test_AF.cpp: compiler error without this
        TAG(std::string n, const std::vector<std::uint8_t>& d) : name(std::move(n)), data(d) {}
    };
    using TAGitems = std::vector<TAG>;
}
