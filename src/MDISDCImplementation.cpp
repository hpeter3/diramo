/*
 * MDISDCImplementation.cpp
 * Author: Peter Adam Homolya
 * Purpose: SDC implementation for ETSI TS 102 820 (robm, sdci and sdc_ TAGs)
 * SPDX-License-Identifier: <TODO>
*/

#include "MDISDCImplementation.hpp"
#include "util/BitIO.hpp"
#include "util/CRC16.h"


namespace diramo {
    TAG robmTAG::build(SDC::RobustnessMode robustnessMode) {
        BitIO data;
        data.writeByte(static_cast<std::uint8_t>(robustnessMode));
        return {"robm", data.data()};
    }

    TAG sdciTAG::build(const MultiplexDescription& multiplexDescription) {
        BitIO data;

        std::uint8_t protection = 0;
        BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartA, multiplexDescription.protectionLevelPartA);
        BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartB, multiplexDescription.protectionLevelPartB);

        data.writeByte(protection);

        if(multiplexDescription.streams.size() > 4 || multiplexDescription.streams.empty()) {
            throw std::invalid_argument("sdciTAG::build: MSC stream count must be between 1 and 4");
        }

        for (const auto& stream : multiplexDescription.streams) {
            std::uint32_t descriptor = 0;
            BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartA, stream.dataLengthPartA);
            BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartB, stream.dataLengthPartB);

            data.writeBits(descriptor, MultiplexDescription::StreamDescription::BitLength);


        }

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

        sdc.crc = CCRC16::compute(data.data());
        data.writeBits(sdc.crc, 16);


        return TAG{"sdc_", data.data()};
    }
}
