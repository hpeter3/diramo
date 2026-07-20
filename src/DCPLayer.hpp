#pragma once
#include <vector>
#include <cstdint>


class DCPLayer {
public:
    DCPLayer() = default;

    // DCP uri?
    //void setupNetwork(); // source and destination addresses, ports, sockets, we shall use UDP DCP
    //bool sendAF(, std::uint16_t SEQ);

    void AFPacketGenerator(std::vector<uint8_t> &outval, const std::vector<std::string>& TAGitems, std::uint16_t SEQ);
};