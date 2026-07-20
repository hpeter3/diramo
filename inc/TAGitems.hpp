#pragma once
#include <string>
#include <cstdint>
#include <vector>

// usage could be: diramo::TAGitems MDIframe = {
//     {"*ptr", ptrData},
//     {"dlfc", dlfcData}}
//     {"str0", str0Data}, //MSC!!
//      etc
// easy to iterate I think

namespace diramo {
    struct TAG {
        std::string name;
        std::vector<std::uint8_t> data;
    };
    using TAGitems = std::vector<TAG>;
};
