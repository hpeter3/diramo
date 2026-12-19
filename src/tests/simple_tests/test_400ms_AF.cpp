/*
 * test_400ms_AF.cpp
 * Author: Peter Adam Homolya
 * Purpose: Testing the AF packet generation (sending AF packets every 400ms)
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#include <cstdint>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cerrno>
#include <system_error>

#include <chrono>
#include <thread>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <boost/crc.hpp>

// this kind of include is temporary!
#include "../../DCPLayer.hpp"
#include "../../../inc/TAGitems.hpp"
#include "../../util/BitIO.hpp"
#include "../../../inc/SDC.hpp"
#include "../../FACImplementation.hpp"
#include "../../SDCImplementation.hpp"
#include "../../config/Configurator.hpp"
#include "../../SlideShowEncoder.hpp"
#include "../../MSCDataGroupEncoder.hpp"
#include "../../MSCPacketEncoder.hpp"

/*
 * Wireshark is needed for verifying
 * https://github.com/wireshark/wireshark/blob/master/epan/dissectors/packet-dcp-etsi.c
 * Huge thanks to the Wireshark team and Julian Cable for their work on the DCP dissector
 * it is a great reference for DCP and the AF packet structure
*/

/*
 * TODO: verify CRC8, Dream could find the FAC  but it was red, meaning CRC error <--- FIXED: CRC8 init value was wrong
 * config.json FAC parts work correctly (spectrum occupancy is derived from SDC MultiplexDescription)
 * TODO: "Number of services" and the  repetition pattern
 * TODO: SDC (sdc_ every third, sdci_ every frame etc..) <--- DONE(mostly)
 * SDC: data entities 0,1 and 12 work flawlessly
 * 
 * DCPLayer: switch to boost CRC
*/

/*
g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_400ms_AF.cpp ../../DCPLayer.cpp ../../util/BitIO.cpp ../../util/CRC16.cpp ../../util/CRC8.cpp ../../config/Configurator.cpp ../../FACImplementation.cpp ../../SDCImplementation.cpp ../../SlideShowEncoder.cpp ../../MSCDataGroupEncoder.cpp ../../MSCPacketEncoder.cpp -lboost_json



CMake:
go to the top dir of the project (should be diramo) and run:
cmake -S . -B build -DTEST=ON
cmake --build build -j
ctest --test-dir build -VV

NOTE: actual release versions of Diramo shouldn't contain throws for obvious reasons

Wireshark filter: dcp-tpl && !icmp
*/

std::uint8_t encodeRobustnessMode(diramo::SDC::RobustnessMode mode) {
    switch (mode){
    case diramo::SDC::RobustnessMode::A: return 0;
    case diramo::SDC::RobustnessMode::B: return 1;
    case diramo::SDC::RobustnessMode::C: return 2;
    case diramo::SDC::RobustnessMode::D: return 3;
    case diramo::SDC::RobustnessMode::E: return 4;
    }

    throw std::logic_error("invalid robustness mode");
}

std::uint8_t encodeRobustnessMode(diramo::FAC::RobustnessMode mode) {
    switch (mode){
    case diramo::FAC::RobustnessMode::A: return 0;
    case diramo::FAC::RobustnessMode::B: return 1;
    case diramo::FAC::RobustnessMode::C: return 2;
    case diramo::FAC::RobustnessMode::D: return 3;
    case diramo::FAC::RobustnessMode::E: return 4;
    }

    throw std::logic_error("invalid robustness mode");
}
namespace{



std::uint16_t calculateTestCRC(
    const std::uint8_t* data,
    std::size_t size)
{
    using CRC16boost =
        boost::crc_optimal<
            16,
            0x1021,
            0xFFFF,
            0xFFFF,
            false,
            false>;

    CRC16boost crc;
    crc.process_bytes(data, size);
    return crc.checksum();
}
}
int main() {
    const std::string destinationIP = "127.0.0.1";
    const std::uint16_t destinationPort = 3002;

    // Load configuration once.
    //const diramo::DRMConfig config = diramo::Configurator::load("../../config/config.json");
    
    #ifndef DIRAMO_CONFIG_FILE
    #define DIRAMO_CONFIG_FILE "../../config/config.json"
    #endif

    const diramo::DRMConfig config = diramo::Configurator::load(DIRAMO_CONFIG_FILE);
    const auto mot = diramo::SlideShowEncoder::encode("test.jpg");

    if (mot.header.size() < 7)
        throw std::runtime_error("MOT header is unexpectedly short");

    std::cout << "MOT header: ";

    for (std::size_t i = 0; i < mot.header.size(); ++i) {
        std::cout
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<unsigned>(mot.header[i])
            << ' ';
    }

    std::cout << std::dec << '\n';

    std::cout << "MOT header size: "
            << mot.header.size()
            << " bytes\n";

    std::cout << "MOT body size: "
            << mot.body.size()
            << " bytes\n";

    const auto mscGroups =
    diramo::MSCDataGroupEncoder::encodeMOT(
        mot.header,
        mot.body,
        0,  // TID
        0   // continuity index
    );

    //std::size_t motGroupIndex = 0;

    std::cout << "MSC data groups: "
            << mscGroups.size()
            << '\n';

    for (std::size_t i = 0; i < mscGroups.size(); ++i) {
        std::cout
            << "  group "
            << i
            << ": "
            << mscGroups[i].size()
            << " bytes\n";
    }
    

    for (std::size_t i = 0; i < mscGroups.size(); ++i) {
        const auto& group = mscGroups.at(i);

        if (group.size() < 11)
            throw std::runtime_error("MSC group is too short");

        const std::uint8_t dgType =
            group[0] & 0x0F;

        const std::uint8_t continuityIndex =
            static_cast<std::uint8_t>((group[1] >> 4) & 0x0F);

        const bool lastSegment =
            (group[2] & 0x80U) != 0;

        const std::uint16_t segmentNumber =
            static_cast<std::uint16_t>(
                ((static_cast<std::uint16_t>(group[2] & 0x7FU)) << 8) |
                static_cast<std::uint16_t>(group[3]));

        const std::size_t segmentLength =
            (static_cast<std::size_t>(group[7] & 0x1FU) << 8) |
            static_cast<std::size_t>(group[8]);

        std::cout
            << "DG " << i
            << ": type=" << static_cast<unsigned>(dgType)
            << " CI=" << static_cast<unsigned>(continuityIndex)
            << " segment=" << segmentNumber
            << " length=" << segmentLength
            << " last=" << lastSegment
            << '\n';

        if (segmentLength + 11 != group.size())
            throw std::runtime_error(
                "MSC group size does not match segment length");

        const std::uint16_t calculated =
            calculateTestCRC(group.data(), group.size() - 2);

        const std::uint16_t stored =
            static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(group[group.size() - 2]) << 8) |
                static_cast<std::uint16_t>(group[group.size() - 1]));

        if (calculated != stored)
            throw std::runtime_error(
                "CRC verification failed for group " +
                std::to_string(i));
    }

    if (config.fac.channel.robustnessMode == diramo::FAC::RobustnessMode::E) {
        std::cerr << "Mode E is not supported by this test yet." << std::endl;
        return 1;
    }

    // *ptr TAG
    BitIO ptrData;
    ptrData.writeBytes("DMDI");
    ptrData.writeBits(1, 16);
    ptrData.writeBits(0, 16);

    // robm TAG
    // TODO: get robustness mode from the config.json (via Configurator)
    BitIO robmData;
    //robmData.writeBits(encodeRobustnessMode(diramo::SDC::RobustnessMode::A), 8);
    robmData.writeBits(encodeRobustnessMode(config.fac.channel.robustnessMode), 8);
    
    // sdci TAG
    // can't verify it via Dream, but Wireshark shows something :D
    BitIO sdciData;
    sdciData = diramo::SDCSerializer::build(config.multiplexDescription);




    //BitIO str0Data;
    //str0Data.writeBytes("It just werks :^)");
    const int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
        throw std::system_error(errno, std::system_category(), "Failed to create socket");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(destinationPort);

    if (inet_pton(AF_INET, destinationIP.c_str(), &addr.sin_addr) != 1) {
        close(sock);
        std::cerr << "Invalid IP address." << std::endl;
        return 1;
    }

    std::uint8_t drmPacketContinuityIndex = 0;
    std::size_t motGroupIndex = 0;
    std::uint32_t logicalFrameCount = 0;
    std::uint16_t sequenceNumber = 0;
    std::cout << "Start"<< std::endl;
    constexpr auto framePeriod = std::chrono::milliseconds(400);
    auto nextFrameTime = std::chrono::steady_clock::now();

    DCPLayer dcp;

    while (true) {


        const auto& drmDataUnit = mscGroups.at(motGroupIndex);

        /*
        BitIO str0Data;
        str0Data.writeBytes(drmDataUnit);*/

        BitIO dlfcData;
        /*
        "In the event that the maximum value is reached, the counter shall reset to zero …, FFFFFFE16 ,
        FFFFFFFF16 , 00000000 16 , 0000000116 , …."
        */
        if(logicalFrameCount > 0xFFFFFFFF)
            logicalFrameCount = 0;

        dlfcData.writeBits(logicalFrameCount, 32);

        const BitIO facData = diramo::FACImplementation::encode(config.fac);
        const BitIO multiplexDescriptionData = diramo::SDCSerializer::build(config.multiplexDescription);

        // DEBUG
        std::cout
            << "MSC protection A: "
            << static_cast<unsigned>(
                config.multiplexDescription.protectionLevelPartA)
            << "\nMSC protection B: "
            << static_cast<unsigned>(
                config.multiplexDescription.protectionLevelPartB)
            << '\n';

        for (std::size_t i = 0;
            i < config.multiplexDescription.streams.size();
            ++i) {

            const auto& s =
                config.multiplexDescription.streams.at(i);

            std::cout
                << "stream " << i
                << ": A=" << s.dataLengthPartA
                << " B=" << s.dataLengthPartB
                << '\n';
        }
        const BitIO labelData = diramo::SDCSerializer::build(config.labels.at(0));
        const BitIO languageAndCountryData = diramo::SDCSerializer::build(config.languageAndCountries.at(0));

        // data entity 5 for data
        // TODO: get that from config???
        // const BitIO applicationInformationData = diramo::SDCSerializer::build(config.services.at(0), config.mscStreams.at(0));
        diramo::ApplicationInformation applicationInformation;

        //applicationInformation.shortId = config.services.at(0).shortId;
        applicationInformation.shortId = 0;
        applicationInformation.streamId = 0;
        applicationInformation.packetMode = diramo::ApplicationInformation::PacketMode::Packet;

        diramo::ApplicationInformation::PacketDescriptor descriptor;

        descriptor.dataUnitIndicator = diramo::ApplicationInformation::PacketDescriptor::DataUnitIndicator::DataUnits;
        descriptor.packetId = config.services.at(0).application.packetId;
        descriptor.enhancementFlag = false;
        descriptor.applicationDomain = 1; // which is DAB, (0 is DRM) but we need it bcz of SLideShow

        descriptor.packetLength = 255; // 

        applicationInformation.descriptor = descriptor;
        applicationInformation.applicationData = {0x00, 0x02};

        //DEBUG
        // drmPacketContinuityIndex
        const auto mscPackets =
            diramo::MSCPacketEncoder::encodeDataUnit(
                drmDataUnit,
                descriptor.packetId,
                drmPacketContinuityIndex,
                descriptor.packetLength);

        for (const auto& packet : mscPackets) {
            if (packet.size() !=
                static_cast<std::size_t>(descriptor.packetLength) + 3U) {
                throw std::runtime_error(
                    "MSC packet has incorrect size");
            }
        }

        // MSC
        BitIO str0Data;

        /*
        rewrite needed for SlideShow encoding and MSC related stuff:
        this is for DAB MOT (DAB data group), 
        but according to ETSI TS 101 968 V1.4.1 5.2.2 MOT over DRM 
        these DAB MSC data groups are mapped directly to a DRM Data Unit

        
        "For DRM, each DAB MSC data group is mapped directly to a DRM data unit. The DRM data unit is split into packets
        of any suitable size and transported using the DRM Packet Mode protocol (as specified in ETSI ES 201 980 [1]).
        Figure 3 shows this procedure. "FF" and "LF" represent the state of the "first flag" and "last flag" bits for each packet."
        */

        /*for (const auto& packet : mscPackets) {
            
            str0Data.writeBytes(packet);
        }       */    
       
        // DEBUG
        for (std::size_t i = 0; i < mscPackets.size(); ++i) {
            const auto& packet = mscPackets.at(i);

            if (packet.size() != static_cast<std::size_t>(descriptor.packetLength) + 3U) {
                throw std::runtime_error("MSC packet has incorrect size");
            }

            std::cout
                << "  packet "
                << i
                << ": "
                << packet.size()
                << " bytes"
                << " header=0x"
                << std::hex
                << std::setw(2)
                << std::setfill('0')
                << static_cast<unsigned>(packet[0])
                << std::dec
                << '\n';

            str0Data.writeBytes(packet);
        }

        drmPacketContinuityIndex = static_cast<std::uint8_t>((drmPacketContinuityIndex + mscPackets.size()) & 0x07U);
        std::cout << "DRM data unit size: " << drmDataUnit.size() << " bytes\n";
        std::cout << "MSC packets: " << mscPackets.size() << '\n';

        for (std::size_t i = 0; i < mscPackets.size(); ++i) {
            std::cout
                << "  packet "
                << i
                << ": "
                << mscPackets.at(i).size()
                << " bytes\n";
        }

        const BitIO applicationInformationData = diramo::SDCSerializer::build(applicationInformation);

        std::cout << "Application Information: ";

        for (const auto byte : applicationInformationData.data()) {
            std::cout
                << std::hex
                << std::setw(2)
                << std::setfill('0')
                << static_cast<unsigned>(byte)
                << ' ';
        }

        std::cout << std::dec << "\nApplication Information bits: " << applicationInformationData.bitSize() << '\n';

        // data entity 9 for audio

        // DEBUG
        //std::cout << "MultiplexDescription: " << multiplexDescriptionData.bitSize() << " bits" << std::endl;
        //std::cout << "Label: " << labelData.bitSize() << " bits" << std::endl;
        //std::cout << "LanguageAndCountry: " << languageAndCountryData.bitSize() << " bits" << std::endl;

        const BitIO multiplexDescriptionEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::MultiplexDescription, false, multiplexDescriptionData);
        const BitIO labelEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::Label, false, labelData);
        const BitIO languageAndCountryEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::LanguageAndCountry, false, languageAndCountryData);
        const BitIO applicationInformationEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::ApplicationInformation, false, applicationInformationData);
        
        BitIO sdcEntities;
        sdcEntities.writeBytes(multiplexDescriptionEntity.data());
        sdcEntities.writeBytes(labelEntity.data());
        sdcEntities.writeBytes(languageAndCountryEntity.data());
        sdcEntities.writeBytes(applicationInformationEntity.data());

        diramo::SDC sdc = config.sdc;
        sdc.data = sdcEntities.data();


        const BitIO sdcData = diramo::SDCSerializer::buildSDC(sdc);

        //std::cout << "SDC: " << sdcData.size() << " bytes" << std::endl;
        //std:: cout << "SDC data: ";
        /*for (const auto byte : sdcData.data()) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned>(byte) << ' ';
        }
        std::cout << std::dec << std::endl;*/

        if (facData.bitSize() != 72) {
            close(sock);
            throw std::runtime_error("Expected 72-bit FAC for robustness modes A-D");
        }

        // if it's the third frame we can send sdc_ TAG
        // track via logicalFrameCount or every third frame or maybe a separate SuperFrame generator
        diramo::TAGitems MDIframe; // it works!!

        // lol, it just works :DD
        if(logicalFrameCount % 3 == 0) {
            //std::cout << "Sending SDC TAG as well" << std::endl;
            MDIframe = {
            {"*ptr", ptrData.data()},
            {"dlfc", dlfcData.data()},
            {"fac_", facData.data()},
            {"sdc_", sdcData.data()},
            {"robm", robmData.data()},
            {"sdci", sdciData.data()},
            {"str0", str0Data.data()}
        };

        } else {
            //std::cout << "Not sending SDC TAG" << std::endl;
            MDIframe = {
            {"*ptr", ptrData.data()},
            {"dlfc", dlfcData.data()},
            {"fac_", facData.data()},
            {"robm", robmData.data()},
            {"sdci", sdciData.data()},
            {"str0", str0Data.data()}
        };
        }



        std::vector<std::uint8_t> packet;

        dcp.AFPacketGenerator(
            packet,
            MDIframe,
            sequenceNumber
        );

        if (packet.empty()) {
            close(sock);
            throw std::runtime_error("AFPacketGenerator produced an empty packet");
        }

        const ssize_t sent = sendto(
            sock,
            reinterpret_cast<const char*>(packet.data()),
            packet.size(),
            0,
            reinterpret_cast<const sockaddr*>(&addr),
            sizeof(addr)
        );

        if (sent < 0) {
            close(sock);
            throw std::system_error(errno, std::system_category(), "Failed to send packet");
        }

        std::cout << "Sent frame " << logicalFrameCount << " | SEQ " << sequenceNumber << " | " << sent << " bytes" << std::endl;

        ++logicalFrameCount;
        ++sequenceNumber;

        ++motGroupIndex;
        if (motGroupIndex >= mscGroups.size())
            motGroupIndex = 0;

        // Wait until the next 400 ms boundary
        // TODO: research needed: AT LEAST 400ms or avg 400ms, or a normal distribution around 400ms
        // Dream didn't complain, even if it was bit less or more than 400ms
        // Good for now I guess 
        nextFrameTime += framePeriod;
        std::this_thread::sleep_until(nextFrameTime);
    }

    close(sock);
    return 0;
}

