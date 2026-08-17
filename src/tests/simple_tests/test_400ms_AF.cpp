/*
 * test_400ms_AF.cpp
 * Author: Peter Adam Homolya
 * Purpose: Testing the AF packet generation (sending AF packets every 400ms)
 * SPDX-License-Identifier: <TODO>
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

// this kind of include is temporary!
#include "../../DCPLayer.hpp"
#include "../../../inc/TAGitems.hpp"
#include "../../util/BitIO.hpp"
#include "../../../inc/SDC.hpp"
#include "../../FACImplementation.hpp"
#include "../../SDCImplementation.hpp"
#include "../../config/Configurator.hpp"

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
*/

/*
g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_400ms_AF.cpp ../../DCPLayer.cpp ../../util/BitIO.cpp ../../util/CRC16.cpp ../../util/CRC8.cpp ../../config/Configurator.cpp ../../FACImplementation.cpp ../../SDCImplementation.cpp -lboost_json


TODO: CMake or Makefile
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

int main() {
    const std::string destinationIP = "127.0.0.1";
    const std::uint16_t destinationPort = 3002;

    // Load configuration once.
    const diramo::DRMConfig config = diramo::Configurator::load("../../config/config.json");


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




    BitIO str0Data;
    str0Data.writeBytes("It just werks :^)");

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



    std::uint32_t logicalFrameCount = 0;
    std::uint16_t sequenceNumber = 0;

    constexpr auto framePeriod = std::chrono::milliseconds(400);
    auto nextFrameTime = std::chrono::steady_clock::now();

    DCPLayer dcp;

    while (true) {

        BitIO dlfcData;
        dlfcData.writeBits(logicalFrameCount, 32);

        const BitIO facData = diramo::FACImplementation::encode(config.fac);
        const BitIO multiplexDescriptionData = diramo::SDCSerializer::build(config.multiplexDescription);
        const BitIO labelData = diramo::SDCSerializer::build(config.labels.at(0));
        const BitIO languageAndCountryData = diramo::SDCSerializer::build(config.languageAndCountries.at(0));


        std::cout << "MultiplexDescription: " << multiplexDescriptionData.bitSize() << " bits" << std::endl;
        std::cout << "Label: " << labelData.bitSize() << " bits" << std::endl;
        std::cout << "LanguageAndCountry: " << languageAndCountryData.bitSize() << " bits" << std::endl;

        const BitIO multiplexDescriptionEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::MultiplexDescription, false, multiplexDescriptionData);
        const BitIO labelEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::Label, false, labelData);
        const BitIO languageAndCountryEntity = diramo::SDCSerializer::buildEntity(diramo::SDCDataEntity::Type::LanguageAndCountry, false, languageAndCountryData);

        BitIO sdcEntities;
        sdcEntities.writeBytes(multiplexDescriptionEntity.data());
        sdcEntities.writeBytes(labelEntity.data());
        sdcEntities.writeBytes(languageAndCountryEntity.data());

        diramo::SDC sdc = config.sdc;
        sdc.data = sdcEntities.data();


        const BitIO sdcData = diramo::SDCSerializer::buildSDC(sdc);

        std::cout << "SDC: " << sdcData.size() << " bytes" << std::endl;
        std:: cout << "SDC data: ";
        for (const auto byte : sdcData.data()) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned>(byte) << ' ';
        }
        std::cout << std::dec << std::endl;

        if (facData.bitSize() != 72) {
            close(sock);
            throw std::runtime_error("Expected 72-bit FAC for robustness modes A-D");
        }

        // if it's the third frame we can send sdc_ TAG
        // track via logicalFrameCount or every third frame or maybe a separate SuperFrame generator
        diramo::TAGitems MDIframe; // it works!!

        // lol, it just works :DD
        if(logicalFrameCount % 3 == 0) {
            std::cout << "Sending SDC TAG as well" << std::endl;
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
            std::cout << "Not sending SDC TAG" << std::endl;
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

