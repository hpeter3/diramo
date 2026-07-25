/*
* SDCImplementation.hpp
* Author: Peter Adam Homolya
* Purpose: Implementation of SDC.hpp (ETSI ES 201 980 V4.3.1 6.4 SDC)
* SPDX-License-Identifier: <TODO>
*/

#pragma once

#include <cstdint>
#include <vector>

#include "../inc/SDC.hpp"

namespace diramo::SDCSerializer {

    std::vector<std::uint8_t> build(const MultiplexDescription&);
    std::vector<std::uint8_t> build (const Label&);
    std::vector<std::uint8_t> build(const ConditionalAccess&);
    std::vector<std::uint8_t> build(const MFNInformation&);
    std::vector<std::uint8_t> build(const ScheduleDefinition&);
    std::vector<std::uint8_t> build(const ApplicationInformation&);
    std::vector<std::uint8_t> build(const AnnouncementSupportAndSwitching&);
    std::vector<std::uint8_t> build(const RegionDefinition&);
    std::vector<std::uint8_t> build(const TimeAndDate&);
    std::vector<std::uint8_t> build(const AudioInformation&);
    std::vector<std::uint8_t> build(const FACChannelParameters&);
    std::vector<std::uint8_t> build(const OtherServices&);
    std::vector<std::uint8_t> build(const LanguageAndCountry&);
    std::vector<std::uint8_t> build(const DetailedRegionDefinition&);
    std::vector<std::uint8_t> build(const PacketStreamFECParameters&);
    std::vector<std::uint8_t> build(const Extension&);

}
