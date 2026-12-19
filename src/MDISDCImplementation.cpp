/*
 * MDISDCImplementation.cpp
 * Author: Peter Adam Homolya
 * Purpose: SDC implementation for ETSI TS 102 820 (robm, sdci and sdc_ TAGs)
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#include "MDISDCImplementation.hpp"
#include "util/BitIO.hpp"
//#include "util/CRC16.h"
#include <boost/crc.hpp>
#include <iostream>
#include <iomanip>


namespace diramo {
    TAG robmTAG::build(SDC::RobustnessMode robustnessMode) {
        BitIO data;
        data.writeByte(static_cast<std::uint8_t>(robustnessMode));
        return {"robm", data.data()};
    }

    TAG sdciTAG::build(const MultiplexDescription& multiplexDescription) {
        BitIO data;

        //std::uint8_t protection = 0;
        //BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartA, multiplexDescription.protectionLevelPartA);
        //BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartB, multiplexDescription.protectionLevelPartB);

        //data.writeByte(protection);

        data.writeBits(multiplexDescription.protectionLevelPartA, 2);
        data.writeBits(multiplexDescription.protectionLevelPartB, 2);
        if(multiplexDescription.streams.size() > 4 || multiplexDescription.streams.empty()) {
            throw std::invalid_argument("sdciTAG::build: MSC stream count must be between 1 and 4");
        }

        for (const auto& stream : multiplexDescription.streams) {
            if (stream.dataLengthPartA > 4095 || stream.dataLengthPartB > 4095) {
                throw std::invalid_argument("sdciTAG::build: stream length exceeds 12 bits");
            }


            //std::uint32_t descriptor = 0;
            //BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartA, stream.dataLengthPartA);
            //BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartB, stream.dataLengthPartB);
            data.writeBits(stream.dataLengthPartA, 12);
            data.writeBits(stream.dataLengthPartB, 12);

            if(data.bitSize() % 8 != 0) {
                throw std::runtime_error("sdciTAG::build: data bit size is not a multiple of 8");
            }

            //data.writeBits(descriptor, MultiplexDescription::StreamDescription::BitLength);


        }std::cerr << "sdci: ";

for (const auto byte : data.data()) {
    std::cerr << std::hex
              << std::setw(2)
              << std::setfill('0')
              << static_cast<unsigned>(byte)
              << ' ';
}

std::cerr << std::dec
          << "(" << data.bitSize() << " bits)"
          << std::endl;
        return TAG{"sdci", data.data()};
    }

    // we need actual SDC payload data for this
    // hmm, this might be a const SDC&
    TAG sdc_TAG::build(SDC sdc) {
        BitIO data;

        std::uint8_t header = 0;
        BitIO::setField(header, SDC::Layout::AFSIndex, sdc.AFSIndex);
        data.writeByte(header);

        data.writeBytes(sdc.data);

        //sdc.crc = CCRC16::compute(data.data());
        using CRC16boost = boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;
        CRC16boost crc;
        crc.process_bytes(data.data().data(), data.size());
        sdc.crc = crc.checksum();
        data.writeBits(sdc.crc, 16);


        return TAG{"sdc_", data.data()};
    }
}
