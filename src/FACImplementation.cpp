/*
* FACImplementation.cpp
* Author: Peter Adam Homolya
* Purpose: Implementation of FAC.hpp according to ETSI ES 201 980 V4.3.1
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "FACImplementation.hpp"
#include "config/Configurator.hpp"
//#include "util/CRC8.hpp"
#include <boost/crc.hpp>
#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <iomanip>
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

    //DEBUG
    std::cerr
        << "FAC channel serviceConfiguration = "
        << static_cast<unsigned>(fac.channel.serviceConfiguration)
        << '\n';

    std::cerr
        << "FAC service count = "
        << fac.services.size()
        << '\n';

    for (std::size_t i = 0; i < fac.services.size(); ++i) {
        const auto& service = fac.services[i];

        std::cerr
            << "  FAC service " << i
            << ": SID=0x"
            << std::hex << service.serviceIdentifier
            << std::dec
            << " shortId=" << unsigned(service.shortId)
            << " dataService=" << service.dataService
            << " descriptor=" << unsigned(service.serviceDescriptor)
            << '\n';
    }
    BitIO bits;
    encodeChannel(bits, fac.channel);

    for(const auto& service : fac.services) {
        encodeService(bits, service);
    }

    //review:
    
    //using CRC8boost = boost::crc_optimal<8, 0x1D, 0xFF, 0xFF, false, false>;
    using CRC8boost = boost::crc_basic<8>;
    CRC8boost crc(0x1D, 0xFF, 0xFF, false, false);

    bits.forEachBit([&crc](bool bit) {
        crc.process_bit(bit);
    });

    //hmmm
    if(isModeE(fac)) {
        for(int i = 0; i < 4; ++i) {
            crc.process_bit(0); // append 4 bits of 0 for mode E
        }
    }

    //const std::uint8_t crcValue = static_cast<std::uint8_t>(crc.checksum());
    const std::uint8_t crcValue = crc.checksum();
    bits.writeBits(crcValue, 8);
    
    


    
    // another 4 bit alignment for mode E
    // here or in the FAC TAG builder
    
    //DEBUG
    std::cerr << "Encoded FAC (" << bits.bitSize() << " bits): ";

    for (const auto byte : bits.data()) {
        std::cerr
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<unsigned>(byte)
            << ' ';
    }

    std::cerr << std::dec << '\n';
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
