/*
* FACImplementation.hpp
* Author: Peter Adam Homolya
* Purpose: Implementation of FAC.hpp according to ETSI ES 201 980 V4.3.1
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

#include "../inc/FAC.hpp"
#include "util/BitIO.hpp"

#include <string>
#include <vector>


namespace diramo {

class FACImplementation {
public:
    //unneeded since we have a Configurator
    //static FAC fromJSON(const std::string& filename);

    // throw a runtime error if the FAC is invalid
    static void validate(const FAC& fac);

    // serialize
    static BitIO encode(const FAC& fac);
    static FAC decode(const BitIO& bits);

private:
    static void encodeChannel(BitIO& bits, const FAC::Channel& channel);
    static void encodeService(BitIO& bits, const FAC::Service& service);

    static FAC::Channel decodeChannel(const BitIO& bits);
    static FAC::Service decodeService(const BitIO& bits);

    static void validateChannel(const FAC::Channel& channel);
    static void validateService(const FAC::Service& service);

    //placeholder, probably unneeded if we have a Configurator
    //static FAC::Channel parseChannelJSON();
    //static FAC::Service parseServiceJSON();


    // helpers
    static bool isModeE(const FAC& fac);
    static unsigned expectedServiceCount(const FAC& fac);


};



}
