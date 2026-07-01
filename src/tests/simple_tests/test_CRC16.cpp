#include <iostream>
#include <iomanip>
#include <cstdint>
#include <cstring>
#include "../../util/CRC16.h"

int main()
{
    const char* test = "123456789";
    const std::size_t len = std::strlen(test);

    CCRC16 crc;

    crc.reset();
    crc.update(test, len);

    uint16_t result = crc.value();
    uint16_t raw = crc.no_inversion();

    std::cout << "Input: " << test << "\n";

    std::cout << "CRC (inverted): 0x"
              << std::hex << std::uppercase << std::setw(4)
              << std::setfill('0') << result << "\n";

    std::cout << "CRC (raw):      0x"
              << std::hex << std::uppercase << std::setw(4)
              << std::setfill('0') << raw << "\n";

    return 0;
}
