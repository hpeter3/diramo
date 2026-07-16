#include "../../util/BitIO.hpp"
#include "../../../inc/SDC.hpp"

#include <cstdint>
#include <cassert>
#include <iostream>

/*generated via VSCode for testing */

int main() {
    AnnouncementSupportAndSwitching announcement;

    announcement.shortIdFlags = 0b1010;
    announcement.otherService = false;
    announcement.shortIdOrAnnouncementId = 0b10;
    announcement.rfa = 1;

    announcement.supportFlags.bits   = 0x1255; // <---- known bad value for testing 
    announcement.switchingFlags.bits = 0x2AA; // 1010101010

    constexpr unsigned bits = 28;

    std::uint64_t packed = 0;

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::ShortIdFlags,
        announcement.shortIdFlags
    );

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::SameMultiplexOtherService,
        announcement.otherService
    );

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::ShortIdAnnouncementId,
        announcement.shortIdOrAnnouncementId
    );

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::RFA,
        announcement.rfa
    );

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::AnnouncementSupportFlags,
        announcement.supportFlags.bits
    );

    BitIO::setField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::AnnouncementSwitchingFlags,
        announcement.switchingFlags.bits
    );

    std::cout << "packed = 0x" << std::hex << packed<< std::dec<< std::endl;
    const auto decodedShortIdFlags = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::ShortIdFlags
    );

    const auto decodedOtherService = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::SameMultiplexOtherService
    );

    const auto decodedShortIdAnnouncementId = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::ShortIdAnnouncementId
    );

    const auto decodedRFA = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::RFA
    );

    const auto decodedSupportFlags = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::AnnouncementSupportFlags
    );

    const auto decodedSwitchingFlags = BitIO::getField(
        packed,
        bits,
        AnnouncementSupportAndSwitching::Layout::AnnouncementSwitchingFlags
    );

std::cout << "ShortIdFlags:\n"
          << "  expected = " << static_cast<unsigned>(announcement.shortIdFlags)
          << "\n  decoded  = " << decodedShortIdFlags
          << "\n  "
          << ((decodedShortIdFlags == announcement.shortIdFlags) ? "PASS" : "FAIL")
          << "\n\n";

std::cout << "OtherService:\n"
          << "  expected = " << announcement.otherService
          << "\n  decoded  = " << decodedOtherService
          << "\n  "
          << ((decodedOtherService == announcement.otherService) ? "PASS" : "FAIL")
          << "\n\n";

std::cout << "ShortIdAnnouncementId:\n"
          << "  expected = " << static_cast<unsigned>(announcement.shortIdOrAnnouncementId)
          << "\n  decoded  = " << decodedShortIdAnnouncementId
          << "\n  "
          << ((decodedShortIdAnnouncementId == announcement.shortIdOrAnnouncementId) ? "PASS" : "FAIL")
          << "\n\n";

std::cout << "RFA:\n"
          << "  expected = " << static_cast<unsigned>(announcement.rfa)
          << "\n  decoded  = " << decodedRFA
          << "\n  "
          << ((decodedRFA == announcement.rfa) ? "PASS" : "FAIL")
          << "\n\n";

std::cout << "SupportFlags:\n"
          << "  expected = 0x" << std::hex << announcement.supportFlags.bits
          << "\n  decoded  = 0x" << decodedSupportFlags
          << std::dec
          << "\n  "
          << ((decodedSupportFlags == announcement.supportFlags.bits) ? "PASS" : "FAIL")
          << "\n\n";

std::cout << "SwitchingFlags:\n"
          << "  expected = 0x" << std::hex << announcement.switchingFlags.bits
          << "\n  decoded  = 0x" << decodedSwitchingFlags
          << std::dec
          << "\n  "
          << ((decodedSwitchingFlags == announcement.switchingFlags.bits) ? "PASS" : "FAIL")
          << "\n\n";

    std::cout << "shortIdFlags          = " << decodedShortIdFlags  << std::endl;
    std::cout << "otherService          = " << decodedOtherService << std::endl;
    std::cout << "shortIdAnnouncementId = " << decodedShortIdAnnouncementId << std::endl;
    std::cout << "rfa                   = " << decodedRFA << std::endl;
    std::cout << "supportFlags          = 0x" << std::hex << decodedSupportFlags << std::dec << std::endl;
    std::cout << "switchingFlags        = 0x" << std::hex << decodedSwitchingFlags << std::dec << std::endl;
    std::cout << "OK" << std::endl;

    return 0;
}