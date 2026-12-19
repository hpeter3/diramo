/*
* SDCImplementation.hpp
* Author: Peter Adam Homolya
* Purpose: Implementation of SDC.hpp (ETSI ES 201 980 V4.3.1 6.4 SDC)
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

#include <cstdint>
#include <vector>

#include "../inc/SDC.hpp"
#include "util/BitIO.hpp"

namespace diramo::SDCSerializer {

    BitIO build(const MultiplexDescription&);
    BitIO build(const Label&);
    BitIO build(const ConditionalAccess&);
    BitIO build(const MFNInformation&);
    BitIO build(const ScheduleDefinition&);
    BitIO build(const ApplicationInformation&);
    BitIO build(const AnnouncementSupportAndSwitching&);
    BitIO build(const RegionDefinition&);
    BitIO build(const TimeAndDate&);
    BitIO build(const AudioInformation&);
    BitIO build(const FACChannelParameters&);
    BitIO build(const OtherServices&);
    BitIO build(const LanguageAndCountry&);
    BitIO build(const DetailedRegionDefinition&);
    BitIO build(const PacketStreamFECParameters&);
    BitIO build(const Extension&);

    BitIO buildEntity(SDCDataEntity::Type type, bool versionFlag, const BitIO& body);
    BitIO buildSDC(const SDC&);
}
