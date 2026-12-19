/*
 * Configurator.hpp
 * Author: Peter Adam Homolya
 * Purpose: parsing and validating a JSON config for the content server and provide the data for other components in the codebase
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "../../inc/FAC.hpp"
#include "../../inc/SDC.hpp"

namespace diramo {

struct MSCStreamConfig {
	struct Component {
		std::string id;
		std::string type;
		std::uint32_t bitrate = 0;
	};

	std::string id;
	std::string errorProtection;
	std::uint16_t bytesPerFrame = 0;
	std::vector<Component> components;
};

struct ApplicationConfig {
    std::string packetMode;
    std::string dataUnitIndicator;
    std::uint8_t packetId = 0;
    std::string applicationDomain;
};

struct ServiceConfig {
	std::string id;
	std::uint32_t serviceId = 0;
	std::string label;
	std::string country;
	std::uint8_t languageCode = 0;
	std::string language;
	bool audioDataFlag = false;
	std::uint8_t applicationIdentifier = 0;

	ApplicationConfig application;
	std::vector<std::string> dataRefs;
};

struct DRMConfig {
	FAC fac;
	SDC sdc;
	FACChannelParameters channelParameters;
	MultiplexDescription multiplexDescription;
	std::vector<Label> labels;
	std::vector<LanguageAndCountry> languageAndCountries;
	std::vector<MSCStreamConfig> mscStreams;
	std::vector<ServiceConfig> services;
	std::string mdiURI;
	bool crc = false;
};

class Configurator {
public:
	static DRMConfig load(const std::string& filename);
	static DRMConfig loadDefault();
};

}
