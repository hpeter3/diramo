/*
* FACImplementation.cpp
* Author: Peter Adam Homolya
* Purpose: Implementation of FAC.hpp according to ETSI ES 201 980 V4.3.1
* SPDX-License-Identifier: <TODO>
*/

#include "FACImplementation.hpp"
#include "config/Configurator.hpp"
#include "util/CRC8.hpp"

#include <stdexcept>

// TODO: ETSI ES 201 980 V4.3.1 6.3.6 repetition pattern!!

namespace diramo {

/*
FAC FACImplementation::fromJSON(const std::string& filename) {
    return Configurator::load(filename).fac;
}

FAC FACImplementation::fromXML(const std::string& filename) {
    throw std::runtime_error("FACImplementation::fromXML: Not implemented yet");
}
*/
void FACImplementation::validate(const FAC& fac) {

    validateChannel(fac.channel);
    const unsigned expected = expectedServiceCount(fac);

    if(fac.services.size() != expected) {
        throw std::runtime_error("FACImplementation::validate: FAC service count mismatch!!");
    }

    for(const auto& service : fac.services) {
        validateService(service);
    }
}

void FACImplementation::validateChannel(const FAC::Channel& channel) {  
    if(channel.reconfIndex > 7)
        throw std::runtime_error("FACImplementation::validateChannel: reconfIndex exceeds 3 bits");

    if(channel.rfu)
        throw std::runtime_error("FACImplementation::validateChannel: rfu must be 0");

    if(channel.robustnessMode != FAC::RobustnessMode::E && channel.toggleFlag)
        throw std::runtime_error("FACImplementation::validateChannel: toggleFlag must be 0 for robustness modes A-D");


}

void FACImplementation::validateService(const FAC::Service& service) {
    // TODO: Implement 24 bit check

    if(service.shortId > 3)
        throw std::runtime_error("FACImplementation::validateService: shortId exceeds 2 bits");

    if(service.serviceDescriptor > 31)
        throw std::runtime_error("FACImplementation::validateService: serviceDescriptor exceeds 5 bits");

    if(service.rfa !=0)
        throw std::runtime_error("FACImplementation::validateService: rfa must be 0");



}

BitIO FACImplementation::encode(const FAC& fac) {
    validate(fac);

    BitIO bits;
    encodeChannel(bits, fac.channel);

    for(const auto& service : fac.services) {
        encodeService(bits, service);
    }

    //TODO: 
    // copy current bitstream?
    //look up if we have to do something if it's mode E (padding zeros etc)
    //append calculate CRC8 and append
    /*
    maybe:
    BitIO crcInput = bits;
    if(isModeE(fac))
        something something
        
    const std::uint8_t crc = CRC8::compute(crcBits) or crcBits.data()
    
    bits.writeBits(crc,8);

    */
    /*From ETSI ES 201 980 V4.3.1
        6.3.5
        CRC
        The 8-bit Cyclic Redundancy Check shall be calculated on the channel and service parameters. It shall use the generator
        polynomial G8(x) = x8 + x4 + x3 + x2 + 1. See annex D.
        When the RM flag = 0, the CRC is calculated over 64-bits formed by concatenating the 20-bits of channel parameters
        and the 44-bits of service parameters. When the RM flag = 1, the CRC is calculated over 112-bits formed by
        concatenating the 20-bits of channel parameters, the 88-bits of service parameters (2 sets of 44-bits) and 4-bits set to
        zero. These 4-bits are used to calculate the CRC but are not forwarded for coding and transmission.
    
    */
    BitIO crcInput = bits;
    if(isModeE(fac))
        crcInput.writeBits(0,4); // append 4 bits of 0 for mode E

    // value() or compute() is the question
    const std::uint8_t crc = CRC8::compute(crcInput);
    bits.writeBits(crc, 8);

    // another 4 bit alignment for mode E
    // here or in the FAC TAG builder

    return bits;
}

void FACImplementation::encodeChannel(BitIO& bits, const FAC::Channel& channel) {
    bits.writeBits(static_cast<std::uint8_t>(channel.layer), 1);
    bits.writeBits(static_cast<std::uint8_t>(channel.identity), 2);
    bits.writeBits(channel.robustnessMode == FAC::RobustnessMode::E ? 1 : 0, 1);
    bits.writeBits(static_cast<std::uint8_t>(channel.spectrumOccupancy), 3);
    bits.writeBits(static_cast<std::uint8_t>(channel.interLeaver), 1);
    bits.writeBits(static_cast<std::uint8_t>(channel.mscMode), 2);
    bits.writeBits(static_cast<std::uint8_t>(channel.sdcMode), 1);
    bits.writeBits(static_cast<std::uint8_t>(channel.serviceConfiguration), 4);
    bits.writeBits(channel.reconfIndex, 3);
    bits.writeBits(channel.toggleFlag, 1);
    bits.writeBits(0, 1); // rfu
}

void FACImplementation::encodeService(BitIO& bits, const FAC::Service& service) {
    bits.writeBits(service.serviceIdentifier, 24);
    bits.writeBits(service.shortId, 2);
    bits.writeBits(service.audioCA, 1);
    bits.writeBits(static_cast<std::uint8_t>(service.language), 4);
    bits.writeBits(service.dataService, 1);
    bits.writeBits(service.serviceDescriptor, 5);
    bits.writeBits(service.dataCA, 1);
    bits.writeBits(0, 6); // rfa
}


bool FACImplementation::isModeE(const FAC& fac) {
    return fac.channel.robustnessMode == FAC::RobustnessMode::E;
}

unsigned FACImplementation::expectedServiceCount(const FAC& fac) {
    return isModeE(fac) ? 2u : 1u;
}


}
