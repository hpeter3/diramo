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

struct DRMConfig {
	FAC fac;
	SDC sdc;
	FACChannelParameters channelParameters;
	MultiplexDescription multiplexDescription;
	std::vector<Label> labels;
	std::vector<LanguageAndCountry> languageAndCountries;
	std::vector<MSCStreamConfig> mscStreams;
	std::string mdiURI;
	bool crc = false;
};

class Configurator {
public:
	static DRMConfig load(const std::string& filename);
	static DRMConfig loadDefault();
};

}
