/*
 * test_AF.cpp
 * Author: Peter Adam Homolya
 * Purpose: Testing the AF packet generation
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#include <cstdint>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cerrno>
#include <system_error>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

// this kind of include is temporary!
#include "../../DCPLayer.hpp"
#include "../../../inc/TAGitems.hpp"
#include "../../util/BitIO.hpp"
#include "../../../inc/SDC.hpp"
#include "../../FACImplementation.hpp"
#include "../../config/Configurator.hpp"

/*
 * Wireshark is needed for verifying
 * https://github.com/wireshark/wireshark/blob/master/epan/dissectors/packet-dcp-etsi.c
 * Huge thanks to the Wireshark team and Julian Cable for their work on the DCP dissector
 * it is a great reference for DCP and the AF packet structure
*/


/*
yeah, this is how  one would compile this suuurely...
g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wcast-align -Wcast-qual -Wold-style-cast -Wformat=2 -Wundef -Wnull-dereference -Wdouble-promotion -Wimplicit-fallthrough -Wmissing-declarations -Wredundant-decls -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wuseless-cast -Woverloaded-virtual -Wnon-virtual-dtor -Wzero-as-null-pointer-constant -Wextra-semi -fsanitize=undefined test_AF.cpp ../../DCPLayer.cpp ../../util/BitIO.cpp ../../util/CRC16.cpp ../../util/CRC8.cpp ../../config/Configurator.cpp ../../FACImplementation.cpp -lboost_json


TODO: CMake or Makefile
*/

// testing SDC.hpp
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

int main() {
    const std::string destinationIP = "127.0.0.1";
    const std::uint16_t destinationPort = 3002; // can be anything really

    // *ptr TAG
    BitIO ptrData;
    ptrData.writeBytes("DMDI");
    ptrData.writeBits(1, 16);
    ptrData.writeBits(0, 16);

    // dlfc TAG
    // this only makes sense if it's in a loop  :^)
    // good for later
    BitIO dlfcData;
    //static?
    std::uint32_t logicalFrameCount = 0;
    dlfcData.writeBits(logicalFrameCount++, 32);
    
    // fac_ TAG
    const diramo::DRMConfig config = diramo::Configurator::load("../../config/config.json");
    BitIO facData = diramo::FACImplementation::encode(config.fac);

    // sdc_ TAG
    // TODO
    // BitIO sdcData;

    // sdci TAG
    // TODO
    BitIO sdciData;

    /*
    // these come from a DRM Multiplex
    //
    sdciData.writeBits(0, 4); //RFU
    sdciData.writeBits(pla, 2);
    sdciData.writeBits(plb, 2);

    sdciData.writeBits(dataLengthA, 12);
    sdciData.writeBits(dataLengthB, 12);    
    */
    
    sdciData.writeBits(0, 4); //RFU
    sdciData.writeBits(0, 2);
    sdciData.writeBits(0, 2);
    sdciData.writeBits(0, 12);
    sdciData.writeBits(0, 12); 

    //robm TAG
    // hardcoded for now
    BitIO robmData;
    robmData.writeBits(encodeRobustnessMode(diramo::SDC::RobustnessMode::A), 8);

    // str0 TAG
    // Do note that this isn't a real MSC stream
    BitIO str0Data;
    str0Data.writeBytes("It just werks :^)");


    diramo::TAGitems MDIframe = {
        {"*ptr", ptrData.data()},
        {"dlfc", dlfcData.data()},
        {"fac_", facData.data()},
        {"robm", robmData.data()},
        {"sdci", sdciData.data()},
        {"str0", str0Data.data()}
    };

    DCPLayer dcp;
    std::vector<std::uint8_t> packet;
    // ++SEQ
    dcp.AFPacketGenerator(packet, MDIframe, 1);
    if (packet.empty()) {
        std::cerr << "The packet is empty, something went wrong..."<< std::endl;
        return 1;
    }

    std::cout << "Packet size: " << packet.size() << " bytes" << std::endl;
    std::cout << "Packet contents:\n";

    for (std::size_t i = 0; i < packet.size(); ++i) {
        //ugly and long, but it gets the job done
        std::cout << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned>(packet[i])<< ' ';

        if ((i + 1) % 16 == 0)
            std::cout << std::endl;
    }

    std::cout << std::dec << std::endl;


    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        // thx VScode :^)
        throw std::system_error(errno, std::system_category(), "Failed to create socket");
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(destinationPort);

    if (inet_pton(AF_INET, destinationIP.c_str(), &addr.sin_addr) != 1) {
        std::cerr << "Invalid IP address." << std::endl;
        return 1;
    }

    // https://man7.org/linux/man-pages/man2/sendmsg.2.html
    ssize_t sent = sendto(
        sock,
        reinterpret_cast<const char*>(packet.data()),
        packet.size(),
        0,
        reinterpret_cast<sockaddr*>(&addr),
        sizeof(addr));

    if (sent < 0) {
        throw std::system_error(errno, std::system_category(), "Failed to send packet");
    }
    else{
        std::cout << "Successfully sent "<< sent << " bytes to " << destinationIP << ":" << destinationPort << std::endl;
    }


    close(sock);
    return 0;
}
