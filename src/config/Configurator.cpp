/*
 * Configurator.cpp
 * Author: Peter Adam Homolya
 * Purpose: parsing and validating a JSON config for the content server and provide the data for other components in the codebase
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "Configurator.hpp"

#include <boost/json.hpp>

#include <fstream>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <sstream>

// -Wstringop-overflow warning in the boost lib
// disappears with -O0, GCC issue
using boost::json::array;
using boost::json::object;
using boost::json::parse;
using boost::json::value;

namespace diramo {
namespace {

// checks
// for the "std::string_view why": https://www.youtube.com/watch?v=OrQ9swvm_VA 

// string_view why vs const char* why
const boost::json::value& requireField(const boost::json::object& obj,  std::string_view key, std::string_view why) {
	auto it = obj.if_contains(key);
	if (it == nullptr)
        throw std::runtime_error(std::format("Configurator: missing field '{}' in {}", key, why));
    
	return *it;
}

const boost::json::object& asObject(const boost::json::value& val, std::string_view why) {
	if (!val.is_object())
		throw std::runtime_error(std::format("Configurator: expected object for {}", why));
    
	return val.as_object();
}

const boost::json::array& asArray(const boost::json::value& val, std::string_view why) {
	if (!val.is_array())
		throw std::runtime_error(std::format("Configurator: expected array for {}", why));

	return val.as_array();
}

std::string asString(const boost::json::value& val, std::string_view why) {
	if (!val.is_string())
		throw std::runtime_error(std::format("Configurator: expected string for {}", why));

	return std::string(val.as_string().c_str());
}

//review it!
// possible UB??
std::int64_t asInteger(const boost::json::value& val, std::string_view why) {
	if (val.is_int64())
		return val.as_int64();

	if (val.is_uint64()) {
		const auto autoValue = val.as_uint64();
		if (autoValue > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))
			throw std::runtime_error(std::format("Configurator: integer out of range for {}", why));

		return static_cast<std::int64_t>(autoValue);
	}

	throw std::runtime_error(std::format("Configurator: expected integer for {}", why));
}

bool asBool(const boost::json::value& val, std::string_view why) {
	if (!val.is_bool())
		throw std::runtime_error(std::format("Configurator: expected bool for {}", why));

	return val.as_bool();
}

std::uint8_t to_uint8(std::int64_t val, const std::string& why) {
	if (val < 0 || val > 255)
		throw std::runtime_error(std::format("Configurator: value out of range for {}", why));
	
	return static_cast<std::uint8_t>(val);
}

// this is kinda suspicious:
// DRY principle!!
// TODO: check/modify FAC.hpp!!!!!!
FAC::RobustnessMode parseFACRobustnessMode(const std::string& val) {
    if(val.empty())
        throw std::runtime_error("Configurator: robustnessMode is empty");

    switch(val[0]) {
        case 'A': return FAC::RobustnessMode::A;
        case 'B': return FAC::RobustnessMode::B;
        case 'C': return FAC::RobustnessMode::C;
        case 'D': return FAC::RobustnessMode::D;
        case 'E': return FAC::RobustnessMode::E;
        default : throw std::runtime_error("Configurator: invalid robustnessMode");
    }
}

// my idea:
// this will be passed to the SDC
FACChannelParameters::RobustnessMode parseSDCRobustnessMode(const std::string& val) {
    if(val.empty())
        throw std::runtime_error("Configurator: robustnessMode is empty");

    switch(val[0]) {
        case 'A': return FACChannelParameters::RobustnessMode::A;
        case 'B': return FACChannelParameters::RobustnessMode::B;
        case 'C': return FACChannelParameters::RobustnessMode::C;
        case 'D': return FACChannelParameters::RobustnessMode::D;
        case 'E': return FACChannelParameters::RobustnessMode::E;
        default : throw std::runtime_error("Configurator: invalid robustnessMode");
    }
}

FAC::Channel::SpectrumOccupancy parseChannelSpectrumOccupancy(std::int64_t val, FAC::RobustnessMode mode) {
	if (mode == FAC::RobustnessMode::E) {
		if (val != 0)
			throw std::runtime_error("Configurator: mode E spectrum occupancy must be 0");

		return FAC::Channel::SpectrumOccupancy::SO_100_kHz;
	}

	switch (val) {
		case 0 : return FAC::Channel::SpectrumOccupancy::SO_4_5_kHz;
		case 1 : return FAC::Channel::SpectrumOccupancy::SO_5_kHz;
		case 2 : return FAC::Channel::SpectrumOccupancy::SO_9_kHz;
		case 3 : return FAC::Channel::SpectrumOccupancy::SO_10_kHz;
		case 4 : return FAC::Channel::SpectrumOccupancy::SO_18_kHz;
		case 5 : return FAC::Channel::SpectrumOccupancy::SO_20_kHz;
		default: throw std::runtime_error("Configurator: invalid spectrumOccupancy");
	}
}

FAC::Channel::MSCMode parseChannelMSCMode(std::int64_t val) {
    switch(val) {
        case 0: return FAC::Channel::MSCMode::Mode00;
        case 1: return FAC::Channel::MSCMode::Mode11;
        default: throw std::runtime_error("Configurator: invalid mscMode");

    }
}

// uhh
// TODO: review the spec!

/*
FAC::Channel::ServiceConfiguration parseServiceConfiguration(std::size_t serviceCount, std::size_t dataComponentCount) {
	if (serviceCount == 0) {
		return FAC::Channel::ServiceConfiguration::Audio1;
	}
	if (serviceCount == 1) {
		switch (dataComponentCount) {
			case 0: return FAC::Channel::ServiceConfiguration::Audio1;
			case 1: return FAC::Channel::ServiceConfiguration::Audio1Data1;
			case 2: return FAC::Channel::ServiceConfiguration::Audio1Data2;
			default: return FAC::Channel::ServiceConfiguration::Audio1Data3;
		}
	}
	if (serviceCount == 2) {
		switch (dataComponentCount) {
			case 0: return FAC::Channel::ServiceConfiguration::Audio2;
			case 1: return FAC::Channel::ServiceConfiguration::Audio2Data1;
			default: return FAC::Channel::ServiceConfiguration::Audio2Data2;
		}
	}
	if (serviceCount == 3) {
		return dataComponentCount == 0 ? FAC::Channel::ServiceConfiguration::Audio3 : FAC::Channel::ServiceConfiguration::Audio3Data1;
	}
	if (serviceCount >= 4) {
		return dataComponentCount == 0 ? FAC::Channel::ServiceConfiguration::Audio4 : FAC::Channel::ServiceConfiguration::Data4;
	}
	return FAC::Channel::ServiceConfiguration::Audio1;
}
*/
FAC::Channel::ServiceConfiguration parseServiceConfiguration(
    std::size_t audioServiceCount,
    std::size_t dataServiceCount)
{
    if (audioServiceCount == 0) {
        switch (dataServiceCount) {
            case 1: return FAC::Channel::ServiceConfiguration::Data1;
            case 2: return FAC::Channel::ServiceConfiguration::Data2;
            case 3: return FAC::Channel::ServiceConfiguration::Data3;
            case 4: return FAC::Channel::ServiceConfiguration::Data4;
            default: throw std::invalid_argument("parseServiceConfiguration: invalid data service count");
        }
    }

    if (audioServiceCount == 1) {
        switch (dataServiceCount) {
            case 0: return FAC::Channel::ServiceConfiguration::Audio1;
            case 1: return FAC::Channel::ServiceConfiguration::Audio1Data1;
            case 2: return FAC::Channel::ServiceConfiguration::Audio1Data2;
            case 3: return FAC::Channel::ServiceConfiguration::Audio1Data3;
            default: throw std::invalid_argument("parseServiceConfiguration: invalid data service count");
        }
    }

    if (audioServiceCount == 2) {
        switch (dataServiceCount) {
            case 0: return FAC::Channel::ServiceConfiguration::Audio2;
            case 1: return FAC::Channel::ServiceConfiguration::Audio2Data1;
            case 2: return FAC::Channel::ServiceConfiguration::Audio2Data2;
            default: throw std::invalid_argument("parseServiceConfiguration: invalid data service count");
        }
    }

    if (audioServiceCount == 3) {
        switch (dataServiceCount) {
            case 0: return FAC::Channel::ServiceConfiguration::Audio3;
            case 1: return FAC::Channel::ServiceConfiguration::Audio3Data1;
            default: throw std::invalid_argument("parseServiceConfiguration: invalid data service count");
        }
    }

    if (audioServiceCount == 4 && dataServiceCount == 0)
        return FAC::Channel::ServiceConfiguration::Audio4;

    throw std::invalid_argument("parseServiceConfiguration: unsupported service configuration");
}
FAC::Service::Language parseLanguageCode(std::int64_t val) {
	if (val < 0 || val > 15)
		throw std::runtime_error("Configurator: languageCode must be between 0 and 15");

	return static_cast<FAC::Service::Language>(val);
}


// !!
std::uint8_t parseApplicationIdentifier(std::int64_t value) {
    if (value < 0 || value > 31)
        throw std::runtime_error("Configurator: applicationIdentifier must be between 0 and 31");

    return static_cast<std::uint8_t>(value);
}

std::uint8_t parseProgrammeType(std::int64_t value) {
	if (value < 0 || value > 31)
		throw std::runtime_error("Configurator: programmeType must be between 0 and 31");
	
	return static_cast<std::uint8_t>(value);
}

std::uint8_t parseServiceDescriptor(const boost::json::object& obj, bool dataService) {
	if(dataService)
		return parseApplicationIdentifier(asInteger(requireField(obj, "applicationIdentifier", "data service"), "service.applicationIdentifier"));
		//return to_uint8(asInteger(requireField(obj, "applicationIdentifier", "data service"), "service.applicationIdentifier"), "service.applicationIdentifier");

	//return to_uint8(asInteger(requireField(obj, "programmeType", "audio service"), "service.programmeType"), "service.programmeType");
	return parseProgrammeType(asInteger(requireField(obj, "programmeType", "audio service"), "service.programmeType"));
}

Label parseLabel(std::uint8_t shortId, const boost::json::object& serviceObject) {
	Label label;
	label.shortId = shortId;
	label.rfu = 0;
	label.label = asString(requireField(serviceObject, "label", "service label"), "service.label");
	return label;
}

LanguageAndCountry parseLanguageAndCountry(std::uint8_t shortId, const boost::json::object& serviceObject) {
	LanguageAndCountry lac;
	lac.shortId = shortId;
	lac.rfu = 0;

	const std::string language = asString(requireField(serviceObject, "language", "service language"), "service.language");
	if (language.size() != 3) {
		throw std::runtime_error("Configurator: language must be a 3-letter code");
	}
	lac.languageCode = {
		static_cast<char>(std::tolower(static_cast<unsigned char>(language[0]))),
		static_cast<char>(std::tolower(static_cast<unsigned char>(language[1]))),
		static_cast<char>(std::tolower(static_cast<unsigned char>(language[2])))
	};

	const std::string country = asString(requireField(serviceObject, "country", "service country"), "service.country");
	if (country.size() != 2) {
		throw std::runtime_error("Configurator: country must be a 2-letter code");
	}
	lac.countryCode = {
		static_cast<char>(std::tolower(static_cast<unsigned char>(country[0]))),
		static_cast<char>(std::tolower(static_cast<unsigned char>(country[1])))
	};
	return lac;
}

// needs review!
std::size_t countDataRefs(const boost::json::array& services) {
	std::size_t total = 0;
	for (const auto& serviceValue : services) {
		const auto& serviceObject = asObject(serviceValue, "services[]");
		const auto& components = asObject(requireField(serviceObject, "components", "service components"), "service.components");
		const auto* dataRef = components.if_contains("dataRef");
		if (dataRef == nullptr) {
			continue;
		}
		total += asArray(*dataRef, "service.components.dataRef").size();
	}
	return total;
}

std::vector<std::uint8_t> readAllBytes(const std::string& filename) {
	std::ifstream input(filename, std::ios::binary);
	if (!input) {
		throw std::runtime_error("Configurator: failed to open config file: " + filename);
	}

	std::ostringstream buffer;
	buffer << input.rdbuf();
	const std::string text = buffer.str();
	return std::vector<std::uint8_t>(text.begin(), text.end());
}

std::string toText(const std::vector<std::uint8_t>& bytes) {
	return std::string(bytes.begin(), bytes.end());
}


ApplicationConfig parseApplicationConfig(const boost::json::object& serviceObject) {
	ApplicationConfig application;

	const auto& applicationObject = asObject(requireField(serviceObject, "application", "data service"), "service.application");

	application.packetMode = asString(requireField(applicationObject, "packetMode", "service.application"), 
																		"service.application.packetMode");

	if (application.packetMode != "packet")
		throw std::runtime_error("Configurator: only packet application mode is currently supported");

	application.dataUnitIndicator = asString(requireField(applicationObject, "dataUnitIndicator", "service.application"), 
																				"service.application.dataUnitIndicator");

	if (application.dataUnitIndicator != "singlePackets" && application.dataUnitIndicator != "dataUnits")
		throw std::runtime_error("Configurator: invalid application.dataUnitIndicator");

	application.packetId = to_uint8(asInteger(requireField(applicationObject, "packetId", "service.application"), 
																				"service.application.packetId"),
																				"service.application.packetId");

	if (application.packetId > 3)
		throw std::runtime_error("Configurator: application.packetId must be between 0 and 3");

	application.applicationDomain = asString(requireField(applicationObject, "applicationDomain", "service.application"),
																				"service.application.applicationDomain");

	return application;
}



/*
 * TODO1: ProgrammeType conditional: 
 * Audio service: ProgrammeType
 * Data service: Application Identifier
 * Do note that the config.json will EITHER have programmeType OR applicationIdentifier in one service
 *
 * TODO2: serviceDescriptor json value: this shouldn't be part of the config.json; derive it from the programmeType or applicationIdentifier (audio service or data service)
 * update on TODO2: removed the serviceDescriptor from the config.json
 * 
 * TODO3: implement the changes from the update on TODO2 
 * 
 * TODO4: Journaline can be a subservice of an Audio service, CHECK THE SPEC!!!
 *
 * TODO5: JSON "components"+ "dataRef"
 * 
 */
DRMConfig buildConfigFromJson(const boost::json::value& root) {
	const auto& rootObject = asObject(root, "root");
	const auto& drmConfigValue = requireField(rootObject, "drmConfig", "root");
	const auto& drmConfigObject = asObject(drmConfigValue, "drmConfig");

	DRMConfig config;

	const auto& channelParametersValue = requireField(drmConfigObject, "channelParameters", "drmConfig");
	const auto& channelParametersObject = asObject(channelParametersValue, "drmConfig.channelParameters");

	const std::string robustnessModeText = asString(requireField(channelParametersObject, "robustnessMode", "channelParameters"), "channelParameters.robustnessMode");
	const FAC::RobustnessMode robustnessMode = parseFACRobustnessMode(robustnessModeText);
	const auto spectrumOccupancy = parseChannelSpectrumOccupancy(asInteger(requireField(channelParametersObject, "spectrumOccupancy", "channelParameters"), "channelParameters.spectrumOccupancy"), robustnessMode);
	const bool interleaverDepth = asInteger(requireField(channelParametersObject, "interleaverDepth", "channelParameters"), "channelParameters.interleaverDepth") != 0;
	const bool sdcMode = asInteger(requireField(channelParametersObject, "sdcMode", "channelParameters"), "channelParameters.sdcMode") != 0;
	const auto mscMode = parseChannelMSCMode(asInteger(requireField(channelParametersObject, "mscMode", "channelParameters"), "channelParameters.mscMode"));
	const auto& mscProtectionValue = asObject(requireField(channelParametersObject, "mscProtection", "channelParameters"), "channelParameters.mscProtection");
	const auto& sdcValue = asObject(requireField(drmConfigObject, "sdc", "drmConfig"), "drmConfig.sdc");
	
	// count the number of "services" in the JSON
	const auto& servicesValue = asArray(requireField(drmConfigObject, "services", "drmConfig"), "drmConfig.services");
	//const std::size_t dataComponentCount = countDataRefs(servicesValue);

	config.sdc.AFSIndex = to_uint8(asInteger(requireField(sdcValue, "AFSIndex", "sdc"), "sdc.AFSIndex"), "sdc.AFSIndex");

	config.fac.channel.layer = FAC::Channel::Layer::Base;
	config.fac.channel.identity = FAC::Channel::Identity::FirstValid;
	config.fac.channel.rmFlag = robustnessMode == FAC::RobustnessMode::E ? FAC::Channel::RMFlag::ModeE : FAC::Channel::RMFlag::ModeABCD;
	config.fac.channel.robustnessMode = robustnessMode;
	config.fac.channel.spectrumOccupancy = spectrumOccupancy;
	config.fac.channel.interLeaver = interleaverDepth ? FAC::Channel::InterLeaver::Short : FAC::Channel::InterLeaver::Long;
	config.fac.channel.mscMode = mscMode;
	config.fac.channel.sdcMode = sdcMode ? FAC::Channel::SDCMode::Mode1 : FAC::Channel::SDCMode::Mode0;
	//config.fac.channel.serviceConfiguration = parseServiceConfiguration(audioServiceCount, dataServiceCount);
	config.fac.channel.reconfIndex = 0;
	config.fac.channel.toggleFlag = false;
	config.fac.channel.rfu = false;

	config.fac.services.reserve(servicesValue.size());
	config.labels.reserve(servicesValue.size());
	config.languageAndCountries.reserve(servicesValue.size());

	for (std::size_t index = 0; index < servicesValue.size(); ++index) {
		const auto& serviceObject = asObject(servicesValue[index], "services[]");

		ServiceConfig serviceConfig;
		serviceConfig.id = asString(requireField(serviceObject, "id", "service"), "service.id");
		const std::string serviceIdText = asString(requireField(serviceObject, "serviceId", "service"), "service.serviceId");
		serviceConfig.serviceId = static_cast<std::uint32_t>(std::stoul(serviceIdText, nullptr, 16)); // review
		serviceConfig.label = asString(requireField(serviceObject, "label", "service"), "service.label");
		serviceConfig.country = asString(requireField(serviceObject, "country", "service"), "service.country");
		serviceConfig.languageCode = to_uint8(asInteger(requireField(serviceObject, "languageCode", "service"), "service.languageCode"), "service.languageCode");
		serviceConfig.language = asString(requireField(serviceObject, "language", "service"), "service.language");
		serviceConfig.audioDataFlag = asInteger(requireField(serviceObject, "audioDataFlag", "service"), "service.audioDataFlag") != 0;
		serviceConfig.applicationIdentifier = parseApplicationIdentifier(asInteger(requireField(serviceObject, "applicationIdentifier", "service"), "service.applicationIdentifier"));

		// only relevant for data services
		if (serviceConfig.audioDataFlag) {
			serviceConfig.application = parseApplicationConfig(serviceObject);
			// dataRefs
			const auto& components = asObject(requireField(serviceObject, "components", "service"), "service.components");
			const auto* dataRefValue = components.if_contains("dataRef");
			if (dataRefValue != nullptr) {
				const auto& dataRefs = asArray(*dataRefValue, "service.components.dataRef");
				// serviceConfig.dataRefs.reserve(dataRefArray.size());
				
				for (const auto& dataRef : dataRefs) {
					serviceConfig.dataRefs.push_back(asString(dataRef, "service.components.dataRef[]"));
				}	
			
			}
		}



		config.services.push_back(serviceConfig);


		FAC::Service service;
		/*
		const std::string serviceIdText = asString(requireField(serviceObject, "serviceId", "service"), "service.serviceId");
		service.serviceIdentifier = static_cast<std::uint32_t>(std::stoul(serviceIdText, nullptr, 16)); // review, this might be needed as a string
		service.shortId = static_cast<std::uint8_t>(index & 0x03U);
		service.audioCA = false;
		service.language = parseLanguageCode(asInteger(requireField(serviceObject, "languageCode", "service"), "service.languageCode"));

		const bool audioDataFlag = asInteger(requireField(serviceObject, "audioDataFlag", "service"), "service.audioDataFlag") != 0;
		*/
		
		service.serviceIdentifier = serviceConfig.serviceId;
		service.shortId = static_cast<std::uint8_t>(index & 0x03U);
		service.audioCA = false;
		service.language = parseLanguageCode(serviceConfig.languageCode);

		const bool audioDataFlag = serviceConfig.audioDataFlag;
		
		// audioDataFlag==false means audio service!!!
		if(!audioDataFlag)
			throw std::runtime_error("Configurator: Audio isn't implemented yet");

		service.dataService = audioDataFlag;

		// this will be a conditional
		// bcz, if it isn't an audio service
		// then "programmeType" will be omitted in the config!
		// service.serviceDescriptor = to_uint8(asInteger(requireField(serviceObject, "programmeType", "service"), "service.programmeType"), "service.programmeType");
		
		service.serviceDescriptor = parseServiceDescriptor(serviceObject, audioDataFlag);

		// expand FAC::Service to include applicationIdentifier or find an alternative
		//service.applicationIdentifier = parseApplicationIdentifier(asInteger(requireField(serviceObject, "applicationIdentifier", "service"), "service.applicationIdentifier"));


		service.dataCA = false; // Data CA (conditional access) indication: details SDC data entity type 2
		service.rfa = 0;
		config.fac.services.push_back(service);

		config.labels.push_back(parseLabel(service.shortId, serviceObject));
		config.languageAndCountries.push_back(parseLanguageAndCountry(service.shortId, serviceObject));
	}

	std::size_t audioServiceCount = 0;
	std::size_t dataServiceCount = 0;

	for (const auto& service : config.fac.services) {
		if (service.dataService){
			++dataServiceCount;
		}
		else {
			++audioServiceCount;
		}
	}

	config.fac.channel.serviceConfiguration = parseServiceConfiguration(audioServiceCount, dataServiceCount);

	config.channelParameters.enhancementLayer = false;
	config.channelParameters.robustnessMode = parseSDCRobustnessMode(robustnessModeText);
	config.channelParameters.rmFlag = robustnessMode == FAC::RobustnessMode::E;
	config.channelParameters.spectrumOccupancy = static_cast<FACChannelParameters::SpectrumOccupancy>(asInteger(requireField(channelParametersObject, "spectrumOccupancy", "channelParameters"), "channelParameters.spectrumOccupancy"));
	config.channelParameters.interleaverDepth = interleaverDepth;
	config.channelParameters.mscMode = static_cast<FACChannelParameters::MSCMode>(asInteger(requireField(channelParametersObject, "mscMode", "channelParameters"), "channelParameters.mscMode"));
	config.channelParameters.sdcMode = sdcMode;
	config.channelParameters.numberOfServices = static_cast<std::uint8_t>(config.fac.services.size());
	config.channelParameters.rfa = 0;
	config.channelParameters.rfu = false;

	const auto& mscStreamsValue = asArray(requireField(drmConfigObject, "mscStreams", "drmConfig"), "drmConfig.mscStreams");
	config.mscStreams.reserve(mscStreamsValue.size());
	config.multiplexDescription.streams.reserve(mscStreamsValue.size());

	const std::uint8_t protectionLevelPartA = to_uint8(asInteger(requireField(mscProtectionValue, "partA", "mscProtection"), "mscProtection.partA"), "mscProtection.partA");
	const std::uint8_t protectionLevelPartB = to_uint8(asInteger(requireField(mscProtectionValue, "partB", "mscProtection"), "mscProtection.partB"), "mscProtection.partB");
	config.multiplexDescription.protectionLevelPartA = protectionLevelPartA;
	config.multiplexDescription.protectionLevelPartB = protectionLevelPartB;

	for (const auto& streamValue : mscStreamsValue) {
		const auto& streamObject = asObject(streamValue, "mscStreams[]");

		MSCStreamConfig streamConfig;
		streamConfig.id = asString(requireField(streamObject, "id", "msc stream"), "mscStream.id");
		streamConfig.errorProtection = asString(requireField(streamObject, "errorProtection", "msc stream"), "mscStream.errorProtection");
		streamConfig.bytesPerFrame = static_cast<std::uint16_t>(asInteger(requireField(streamObject, "bytesPerFrame", "msc stream"), "mscStream.bytesPerFrame"));

		const auto& componentsValue = asArray(requireField(streamObject, "components", "msc stream"), "mscStream.components");
		streamConfig.components.reserve(componentsValue.size());
		for (const auto& componentValue : componentsValue) {
			const auto& componentObject = asObject(componentValue, "mscStream.components[]");
			MSCStreamConfig::Component component;
			component.id = asString(requireField(componentObject, "id", "msc component"), "mscComponent.id");
			component.type = asString(requireField(componentObject, "type", "msc component"), "mscComponent.type");
			component.bitrate = static_cast<std::uint32_t>(asInteger(requireField(componentObject, "bitrate", "msc component"), "mscComponent.bitrate"));
			streamConfig.components.push_back(component);
		}

		MultiplexDescription::StreamDescription description;
		description.dataLengthPartA = 0;
		description.dataLengthPartB = streamConfig.bytesPerFrame;

		config.mscStreams.push_back(streamConfig);
		config.multiplexDescription.streams.push_back(description);
	}

	config.mdiURI = asString(requireField(drmConfigObject, "mdiURI", "drmConfig"), "drmConfig.mdiURI");
	config.crc = asBool(requireField(drmConfigObject, "crc", "drmConfig"), "drmConfig.crc");

	return config;
}

}

DRMConfig Configurator::load(const std::string& filename) {
	const std::vector<std::uint8_t> bytes = readAllBytes(filename);
	const value parsed = parse(toText(bytes));
	return buildConfigFromJson(parsed);
}

// this WILL cause issues
DRMConfig Configurator::loadDefault() {
	//return load("src/config/config.json");
	return load("config/config.json");
}

}
