#pragma once
#include <vector>
#include <cstdint>
#include "../inc/TAGitems.hpp"

class DCPLayer {
public:
    DCPLayer() = default;

    // Asio lib?
    // manage DCP uris?
    //void setupNetwork(); // source and destination addresses, ports, sockets, we shall use UDP DCP
    //bool sendAF(, std::uint16_t SEQ);
    void AFPacketGenerator(std::vector<uint8_t> &outval, const diramo::TAGitems &TAGitems, std::uint16_t SEQ);
};
