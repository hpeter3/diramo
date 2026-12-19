/*
* SDCImplementation.cpp
* Author: Peter Adam Homolya
* Purpose: Implementation of SDC.hpp (ETSI ES 201 980 V4.3.1 6.4 SDC)
* SPDX-License-Identifier: GPL-3.0-or-later
*/

#include <variant>

#include "SDCImplementation.hpp"
#include "util/BitIO.hpp"
#include <boost/crc.hpp>
#include <iostream>
#include <iomanip>


BitIO diramo::SDCSerializer::build(const MultiplexDescription& multiplexDescription) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.1 Multiplex description data entity - type 0
    if(multiplexDescription.streams.size() > 4 || multiplexDescription.streams.empty()) {
        throw std::invalid_argument("SDCSerializer::build: MSC stream count must be between 1 and 4");
    }

    if(multiplexDescription.protectionLevelPartA > 3 || multiplexDescription.protectionLevelPartB > 3) {
        throw std::invalid_argument("SDCSerializer::build: Protection level parts exceed 2 bits");
    }

    BitIO data;
    //std::uint8_t protection = 0;
    /*
    BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartA, multiplexDescription.protectionLevelPartA);
    BitIO::setField(protection, MultiplexDescription::Layout::ProtectionLevelPartB, multiplexDescription.protectionLevelPartB);
    data.writeBits(protection, 2);*/


    data.writeBits(multiplexDescription.protectionLevelPartA, 2);
    data.writeBits(multiplexDescription.protectionLevelPartB, 2);



    /*
    Note: "When EEP is allocated to the multiplex frame (i.e. only one protection level is used for the MSC) then the data length
          for the part A fields shall be set to 0 and the protection level for part A fields shall be set to 0."
    */

    //VSCode is very helpful, 1 Tab equals this :DD
    for(const auto& stream : multiplexDescription.streams) {
        if(stream.dataLengthPartA > 4095 || stream.dataLengthPartB > 4095) {
            throw std::invalid_argument("SDCSerializer::build: Stream data length parts exceed 12 bits");
        }

        //std::uint32_t descriptor = 0;
        //BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartA, stream.dataLengthPartA);
        //BitIO::setField(descriptor, MultiplexDescription::StreamDescription::Layout::DataLengthPartB, stream.dataLengthPartB);

        //data.writeBits(descriptor, MultiplexDescription::StreamDescription::BitLength);
        data.writeBits(stream.dataLengthPartA, 12);
        data.writeBits(stream.dataLengthPartB, 12);
    }


    std::cerr << "sdci: ";

for (const auto byte : data.data()) {
    std::cerr
        << std::hex
        << std::setw(2)
        << std::setfill('0')
        << static_cast<unsigned>(byte)
        << ' ';
}

std::cerr
    << std::dec
    << "(" << data.bitSize() << " bits)"
    << std::endl;

return data;
    return data;
}

BitIO diramo::SDCSerializer::build(const Label& label) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.2 Label data entity - type 1

    if(label.shortId > 3) {
        throw std::invalid_argument("SDCSerializer::build: Label shortId exceeds 2 bits");
    }

    if(label.rfu != 0) {
        throw std::invalid_argument("SDCSerializer::build: Label rfu must be 0");
    }

    if(label.label.empty() || label.label.size() > 64) {
        throw std::invalid_argument("SDCSerializer::build: Label string must be between 1 and 64 bytes");
    }

    BitIO data;
    std::uint8_t fixedLayout = 0;

    BitIO::setField(fixedLayout, Label::Layout::ShortId, label.shortId);
    BitIO::setField(fixedLayout, Label::Layout::RFU, label.rfu);

    data.writeBits(fixedLayout,4);

    if(label.textControl.has_value()) {
        // const auto& textControl = *label.textControl;
        const auto& textControl = label.textControl.value(); 
        std::uint8_t textControlByte = 0;

        BitIO::setField(textControlByte, TextControl::Layout::Bidi, textControl.bidi ? 1u : 0u);
        BitIO::setField(textControlByte, TextControl::Layout::BaseDirection, static_cast<std::uint8_t>(textControl.baseDirection));
        BitIO::setField(textControlByte, TextControl::Layout::Contextual, textControl.contextual ? 1u : 0u);
        BitIO::setField(textControlByte, TextControl::Layout::Combining, textControl.combining ? 1u : 0u);

        if(textControlByte != 0) {
            data.writeByte(textControlByte);
        }
    }

    // TODO:
    // Write the label string as UTF-8 bytes
    // UTF-8 validator might be needed
    // check for <= 16 displayable characters
    data.writeBytes(label.label);

    return data;
}

BitIO diramo::SDCSerializer::build(const ConditionalAccess& conditionalAccess) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.3 Conditional access parameters data entity - type 2
    if(conditionalAccess.shortId > 3) {
        throw std::invalid_argument("SDCSerializer::build: ConditionalAccess shortId exceeds 2 bits");
    }



    BitIO data;
    std::uint8_t fixedLayout = 0;

    BitIO::setField(fixedLayout, ConditionalAccess::Layout::ShortId, conditionalAccess.shortId);
    BitIO::setField(fixedLayout, ConditionalAccess::Layout::AudioCA, conditionalAccess.audioCA ? 1u : 0u);
    BitIO::setField(fixedLayout, ConditionalAccess::Layout::DataCA, conditionalAccess.dataCA ? 1u : 0u);    
    data.writeByte(fixedLayout);

    // Write the conditional access data
    data.writeBytes(conditionalAccess.systemSpecificInformation);

    return data;
}


BitIO diramo::SDCSerializer::build(const MFNInformation& mfnInformation) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.4 Alternative frequency signalling: Multiple frequency network information data entity - type 3
    if(mfnInformation.frequencies.size() < 1 || mfnInformation.frequencies.size() > 16) {
        throw std::invalid_argument("SDCSerializer::build: MFNInformation frequencies count must be between 1 and 16");
    }

    if(mfnInformation.serviceRestriction != mfnInformation.services.has_value()) {
        throw std::invalid_argument("SDCSerializer::build: MFNInformation serviceRestriction flag and services presence mismatch");
    }

    if(mfnInformation.regionScheduleRestriction != mfnInformation.regionSchedule.has_value()) {
        throw std::invalid_argument("SDCSerializer::build: MFNInformation regionScheduleRestriction flag and regionSchedule presence mismatch");
    }

    BitIO data;
    std::uint8_t flags = 0;

    BitIO::setField(flags, MFNInformation::Layout::SynchronousMultiplex, mfnInformation.synchronousMultiplex ? 1u : 0u);
    BitIO::setField(flags, MFNInformation::Layout::EnhancementLayer, mfnInformation.enhancementLayer ? 1u : 0u);
    BitIO::setField(flags, MFNInformation::Layout::ServiceRestriction, mfnInformation.serviceRestriction ? 1u : 0u);
    BitIO::setField(flags, MFNInformation::Layout::RegionScheduleRestriction, mfnInformation.regionScheduleRestriction ? 1u : 0u);
    data.writeByte(flags);

    if(mfnInformation.services.has_value()) {
        std::uint8_t service = 0;

        BitIO::setField(service, MFNInformation::ServiceRestrictionField::Layout::ShortIdFlags, mfnInformation.services->shortIdFlags);
        BitIO::setField(service, MFNInformation::ServiceRestrictionField::Layout::RFA, 0u); //0
        data.writeByte(service);
    }

    if(mfnInformation.regionSchedule.has_value()) {
        std::uint8_t regionSchedule = 0;

        BitIO::setField(regionSchedule, MFNInformation::RegionSchedule::Layout::RegionId, mfnInformation.regionSchedule->regionId);
        BitIO::setField(regionSchedule, MFNInformation::RegionSchedule::Layout::ScheduleId, mfnInformation.regionSchedule->scheduleId);
        data.writeByte(regionSchedule);
    }

    for(const auto& frequency : mfnInformation.frequencies){
        std::uint16_t value = 0;
        std::uint16_t codedFrequency = 0;

        switch(frequency.multiplier) {
            case MFNInformation::Frequency::Multiplier::x1:
                if(frequency.frequencykHz > 32767) {
                    throw std::invalid_argument("SDCSerializer::build: MFNInformation frequency exceeds 15 bits for multiplier x1");
                }
                codedFrequency = static_cast<std::uint16_t>(frequency.frequencykHz);
                break;
            case MFNInformation::Frequency::Multiplier::x10:
                if(frequency.frequencykHz > 327670 || frequency.frequencykHz % 10 != 0) {
                    throw std::invalid_argument("SDCSerializer::build: invalid MFNInformation x10 frequency");
                }

                codedFrequency = static_cast<std::uint16_t>(frequency.frequencykHz / 10);
                break;
        }

        BitIO::setField(value, MFNInformation::Frequency::Layout::Multiplier, static_cast<std::uint8_t>(frequency.multiplier));
        BitIO::setField(value, MFNInformation::Frequency::Layout::FrequencyValue, codedFrequency);
        data.writeBits(value, 16);

    }

    return data;
}

BitIO diramo::SDCSerializer::build(const ScheduleDefinition& scheduleDefinition) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.5 Alternative frequency signalling: Schedule definition data entity - type 4
    if(scheduleDefinition.scheduleId == 0 || scheduleDefinition.scheduleId > 15)
        throw std::invalid_argument("SDCSerializer::build: ScheduleDefinition scheduleId must be in the range 1-15");

    // At least one day shall be set.
    if(scheduleDefinition.dayCode == 0 || scheduleDefinition.dayCode > 127)
        throw std::invalid_argument("SDCSerializer::build: ScheduleDefinition dayCode must have at least one of the 7 day bits set");


    if(scheduleDefinition.startTime > 1439)
        throw std::invalid_argument("SDCSerializer::build: ScheduleDefinition startTime must be in the range 0-1439");

    if(scheduleDefinition.duration == 0 || scheduleDefinition.duration > 16383)
        throw std::invalid_argument("SDCSerializer::build: ScheduleDefinition duration must be in the range 1-16383");

    BitIO data;
    std::uint32_t field = 0;

    BitIO::setField(field, ScheduleDefinition::Layout::ScheduleId, scheduleDefinition.scheduleId);
    BitIO::setField(field, ScheduleDefinition::Layout::DayCode, scheduleDefinition.dayCode);
    BitIO::setField(field, ScheduleDefinition::Layout::StartTime, scheduleDefinition.startTime);
    BitIO::setField(field, ScheduleDefinition::Layout::Duration, scheduleDefinition.duration);
    data.writeBits(field, ScheduleDefinition::FixedLayoutBits);

    return data;
}

BitIO diramo::SDCSerializer::build(const ApplicationInformation& applicationInformation) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.6 Application information data entity - type 5

    if(applicationInformation.shortId > 3)
        throw std::invalid_argument("SDCSerializer::build: ApplicationInformation shortId exceeds 2 bits");

    if(applicationInformation.streamId > 3)
        throw std::invalid_argument("SDCSerializer::build: ApplicationInformation streamId exceeds 2 bits");
    
    BitIO data;
    std::uint8_t header = 0;

    BitIO::setField(header, ApplicationInformation::Layout::ShortId, applicationInformation.shortId);
    BitIO::setField(header, ApplicationInformation::Layout::StreamId, applicationInformation.streamId);
    BitIO::setField(header, ApplicationInformation::Layout::PacketMode, static_cast<std::uint8_t>(applicationInformation.packetMode));
    
    data.writeBits(header, ApplicationInformation::FixedLayoutBits);

    if(applicationInformation.packetMode == ApplicationInformation::PacketMode::Synchronous) {
        if(!std::holds_alternative<ApplicationInformation::StreamDescriptor>(applicationInformation.descriptor))
            throw std::invalid_argument("SDCSerializer::build: expected StreamDescriptor");

        const auto& descriptor = std::get<ApplicationInformation::StreamDescriptor>(applicationInformation.descriptor);

        if(descriptor.rfa != 0)
            throw std::invalid_argument("SDCSerializer::build: StreamDescriptor rfa must be zero");

        if(descriptor.applicationDomain > 7)
            throw std::invalid_argument("SDCSerializer::build: applicationDomain exceeds 3 bits");

        std::uint8_t field = 0;

        BitIO::setField(field, ApplicationInformation::StreamDescriptor::Layout::RFA, descriptor.rfa);
        BitIO::setField(field, ApplicationInformation::StreamDescriptor::Layout::EnhancementFlag, descriptor.enhancementFlag ? 1u : 0u);
        BitIO::setField(field, ApplicationInformation::StreamDescriptor::Layout::ApplicationDomain, descriptor.applicationDomain);

        data.writeBits(field,ApplicationInformation::StreamDescriptor::FixedLayoutBits);
    } else {

        if(!std::holds_alternative<ApplicationInformation::PacketDescriptor>(applicationInformation.descriptor)) {
            throw std::invalid_argument("SDCSerializer::build: expected PacketDescriptor");
        }

        const auto& descriptor =std::get<ApplicationInformation::PacketDescriptor>(applicationInformation.descriptor);

        if(descriptor.packetId > 3)
            throw std::invalid_argument("SDCSerializer::build: packetId exceeds 2 bits");

        if(descriptor.applicationDomain > 7)
            throw std::invalid_argument("SDCSerializer::build: applicationDomain exceeds 3 bits");


        if(descriptor.packetLength == 0)
            throw std::invalid_argument("SDCSerializer::build: packetLength must be in the range 1-255");

        std::uint16_t field = 0;

        BitIO::setField(field, ApplicationInformation::PacketDescriptor::Layout::DataUnitIndicator, static_cast<std::uint8_t>(descriptor.dataUnitIndicator));
        BitIO::setField(field, ApplicationInformation::PacketDescriptor::Layout::PacketId, descriptor.packetId);
        BitIO::setField(field, ApplicationInformation::PacketDescriptor::Layout::EnhancementFlag,descriptor.enhancementFlag ? 1u : 0u);
        BitIO::setField(field, ApplicationInformation::PacketDescriptor::Layout::ApplicationDomain, descriptor.applicationDomain);
        BitIO::setField(field, ApplicationInformation::PacketDescriptor::Layout::PacketLength, descriptor.packetLength);

        data.writeBits(field, ApplicationInformation::PacketDescriptor::FixedLayoutBits);
    }


    data.writeBytes(applicationInformation.applicationData);

    return data;

}

BitIO diramo::SDCSerializer::build(const AnnouncementSupportAndSwitching& announcementSupportAndSwitching) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.7 Announcement support and switching data entity - type 6

    if(announcementSupportAndSwitching.shortIdFlags > 15)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching shortIdFlags exceeds 4 bits");
    
    if(announcementSupportAndSwitching.shortIdOrAnnouncementId > 3)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching shortIdOrAnnouncementId exceeds 2 bits");

    if(announcementSupportAndSwitching.rfa != 0)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching rfa must be zero");


    // 10 bits for supportFlags and switchingFlags
    // 2^10 - 1 = 1023 = 0x03FF
    constexpr std::uint16_t validAnnouncementMask = 0x03FF;

    // basically
    // ValidAnnouncementMask = 0000001111111111
    // ~ValidAnnouncementMask= 1111110000000000
    if((announcementSupportAndSwitching.supportFlags.bits & ~validAnnouncementMask) != 0)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching supportFlags exceed 10 bits");

    if((announcementSupportAndSwitching.switchingFlags.bits & ~validAnnouncementMask) != 0)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching switchingFlags exceed 10 bits");

    if((announcementSupportAndSwitching.supportFlags.bits &  ~announcementSupportAndSwitching.switchingFlags.bits) != 0)
        throw std::invalid_argument("SDCSerializer::build: AnnouncementSupportAndSwitching switchingFlags may only be set for supported announcement types");
    
    BitIO data;
    std::uint32_t field = 0;

    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::ShortIdFlags, announcementSupportAndSwitching.shortIdFlags);
    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::SameMultiplexOtherService, announcementSupportAndSwitching.otherService ? 1u : 0u);
    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::ShortIdAnnouncementId, announcementSupportAndSwitching.shortIdOrAnnouncementId);
    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::RFA, announcementSupportAndSwitching.rfa);
    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::AnnouncementSupportFlags, announcementSupportAndSwitching.supportFlags.bits);
    BitIO::setField(field, AnnouncementSupportAndSwitching::Layout::AnnouncementSwitchingFlags, announcementSupportAndSwitching.switchingFlags.bits);
    data.writeBits(field, 28);

    return data;

}

BitIO diramo::SDCSerializer::build(const RegionDefinition& regionDefinition) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.8 Alternative frequency signalling: Region definition data entity - type 7

        if(regionDefinition.regionId == 0 || regionDefinition.regionId > 15)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition regionId must be in the range 1-15");

    if(regionDefinition.latitude < -90 || regionDefinition.latitude > 90)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition latitude must be in the range -90-90");

    if(regionDefinition.longitude < -180 || regionDefinition.longitude > 179)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition longitude must be in the range -180-179");

    if(regionDefinition.latitudeExtent > 127)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition latitudeExtent exceeds 7 bits");


    if(regionDefinition.longitudeExtent > 255)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition longitudeExtent exceeds 8 bits");

    if(regionDefinition.latitude + regionDefinition.latitudeExtent > 90)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition latitude + latitudeExtent exceeds +90");

    if(regionDefinition.cirafZones.size() > 16)
        throw std::invalid_argument("SDCSerializer::build: RegionDefinition may contain at most 16 CIRAF zones");

    BitIO data;
    std::uint64_t field = 0;

    BitIO::setField(field, RegionDefinition::Layout::RegionId, regionDefinition.regionId);
    BitIO::setField(field, RegionDefinition::Layout::Latitude, static_cast<std::uint8_t>(regionDefinition.latitude));

    // hmmm
    // uint32_t? 
    const std::uint16_t longitudeValue = static_cast<std::uint16_t>(regionDefinition.longitude) & 0x01FFu; // 9 bits
    BitIO::setField(field, RegionDefinition::Layout::Longitude, longitudeValue);
    //BitIO::setField(field, RegionDefinition::Layout::Longitude, static_cast<std::uint16_t>(regionDefinition.longitude) & 0x01FF); // 9 bits
    BitIO::setField(field, RegionDefinition::Layout::LatitudeExtent, regionDefinition.latitudeExtent);
    BitIO::setField(field, RegionDefinition::Layout::LongitudeExtent, regionDefinition.longitudeExtent);
    data.writeBits(field, RegionDefinition::FixedLayoutBits);

    for(std::uint8_t zone : regionDefinition.cirafZones) {
        if(zone == 0 || zone > 85)
            throw std::invalid_argument("SDCSerializer::build: RegionDefinition cirafZones must be in the range of 1-85");
        data.writeByte(zone);
    }
    return data;
}

BitIO diramo::SDCSerializer::build(const TimeAndDate& time) {
    // ETSI ES 201 980 V4.3.1 
    // 6.4.3.9 Time and date information data entity - type 8

    if(time.mjd > 131071)
        throw std::invalid_argument("SDCSerializer::build: TimeAndDate mjd exceeds 17 bits");
    
    if(time.utc.hours > 23)
        throw std::invalid_argument("SDCSerializer::build: TimeAndDate utc.hours exceeds 23 hours. If you see this, something went terribly wrong :P");

    if(time.utc.minutes > 59)
        throw std::invalid_argument("SDCSerializer::build: TimeAndDate utc.minutes exceeds 59 minutes. If you see this, something went terribly wrong :P");

    BitIO data;
    
    std::uint32_t fixed = 0;
    std::uint16_t utc = 0;

    BitIO::setField(utc, TimeAndDate::UTC::Layout::Hours, time.utc.hours);
    BitIO::setField(utc, TimeAndDate::UTC::Layout::Minutes, time.utc.minutes);
    BitIO::setField(fixed, TimeAndDate::Layout::MJD, time.mjd);
    BitIO::setField(fixed, TimeAndDate::Layout::UTC, utc);
    data.writeBits(fixed, TimeAndDate::FixedLayoutBits);

    if(time.localTimeOffset.has_value()) {
        const auto& lto = *time.localTimeOffset;
        
        if(lto.rfu != 0)
            throw std::invalid_argument("SDCSerializer::build: TimeAndDate localTimeOffset rfu must be zero");

        if(lto.value > 31)
            throw std::invalid_argument("SDCSerializer::build: TimeAndDate localTimeOffset value exceeds 31 half-hours");

        std::uint8_t offset = 0;
        BitIO::setField(offset, TimeAndDate::LocalTimeOffset::Layout::RFU, 0u);
        BitIO::setField(offset, TimeAndDate::LocalTimeOffset::Layout::Sense, static_cast<std::uint8_t>(lto.sense));
        BitIO::setField(offset, TimeAndDate::LocalTimeOffset::Layout::Value, lto.value);
        data.writeByte(offset);
    }

    return data;
}

// this one is basically unused for now
BitIO diramo::SDCSerializer::build(const AudioInformation& audio) { 
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.10 Audio information data entity - type 9

    if(audio.shortId > 3)
        throw std::invalid_argument("SDCSerializer::build: AudioInformation shortId exceeds 2 bits");

    if(audio.streamId > 3)
        throw std::invalid_argument("SDCSerializer::build: AudioInformation streamId exceeds 2 bits");

    if(audio.coderField.rfa > 3)
        throw std::invalid_argument("SDCSerializer::build: AudioInformation coderField.rfa exceeds 2 bits");

    if(audio.rfa != 0)
        throw std::invalid_argument("SDCSerializer::build: AudioInformation rfa must be zero");

    BitIO data;

    //20 bit
    std::uint32_t fixedLayout = 0;

    BitIO::setField(fixedLayout, AudioInformation::Layout::ShortId, audio.shortId);
    BitIO::setField(fixedLayout, AudioInformation::Layout::StreamId, audio.streamId);
    BitIO::setField(fixedLayout, AudioInformation::Layout::AudioCoding, static_cast<std::uint8_t>(audio.audioCoding));
    BitIO::setField(fixedLayout, AudioInformation::Layout::SBRFlag, audio.sbrFlag ? 1u : 0u);
    BitIO::setField(fixedLayout, AudioInformation::Layout::AudioMode, static_cast<std::uint8_t>(audio.audioMode));
    BitIO::setField(fixedLayout, AudioInformation::Layout::AudioSamplingRate, static_cast<std::uint8_t>(audio.audioSamplingRate));
    BitIO::setField(fixedLayout, AudioInformation::Layout::TextFlag, audio.textFlag ? 1u : 0u);
    BitIO::setField(fixedLayout, AudioInformation::Layout::EnhancementFlag, audio.enhancementFlag ? 1u : 0u);

    std::uint8_t coderField = 0;
    BitIO::setField(coderField, {2,3}, static_cast<std::uint8_t>(audio.coderField.mpegSurroundMode));
    BitIO::setField(coderField, {0,2}, audio.coderField.rfa);
    BitIO::setField(fixedLayout, AudioInformation::Layout::CoderField, coderField);
    BitIO::setField(fixedLayout, AudioInformation::Layout::RFA, audio.rfa);

    // since it's 20 bits, 3 bytes needed
    data.writeByte(static_cast<std::uint8_t>(fixedLayout >> 16) & 0xFF);
    data.writeByte(static_cast<std::uint8_t>(fixedLayout >> 8) & 0xFF);
    data.writeByte(static_cast<std::uint8_t>(fixedLayout) & 0xFF);

    // Codec specific
    // n>=0 only for xHE-AAC
    // AAC/reserved must not carry
    if(audio.audioCoding != AudioInformation::AudioCoding::XHE_AAC && !audio.codecSpecificConfig.empty()) {
        throw std::invalid_argument("SDCSerializer::build: AudioInformation codecSpecificConfig must be empty for non-xHE-AAC audio coding");
    }

    data.writeBytes(audio.codecSpecificConfig);

    return data;
}

BitIO diramo::SDCSerializer::build(const FACChannelParameters& fac) {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.11 FAC channel parameters data entity - type 10

    if(fac.numberOfServices > 15)
        throw std::invalid_argument("SDCSerializer::build: FACChannelParameters numberOfServices exceeds 4 bits");

    if(fac.rfa != 0)
        throw std::invalid_argument("SDCSerializer::build: FACChannelParameters rfa must be zero");

    std::uint8_t robustnessValue = 0;
    bool rmFlag = fac.rmFlag;

    switch(fac.robustnessMode) {
        case FACChannelParameters::RobustnessMode::A:
            if(rmFlag)
                throw std::invalid_argument("SDCSerializer::build: FACChannelParameters Robustness Mode A requires rmFlag to be false");
            robustnessValue = 0;
            break;
        
        case FACChannelParameters::RobustnessMode::B:
            if(rmFlag)
                throw std::invalid_argument("SDCSerializer::build: FACChannelParameters Robustness Mode B requires rmFlag to be false");
            robustnessValue = 1;
            break;
        
        case FACChannelParameters::RobustnessMode::C:
            if(rmFlag)
                throw std::invalid_argument("SDCSerializer::build: FACChannelParameters Robustness Mode C requires rmFlag to be false");
            robustnessValue = 2;
            break;

        case FACChannelParameters::RobustnessMode::D:
            if(rmFlag)
                throw std::invalid_argument("SDCSerializer::build: FACChannelParameters Robustness Mode D requires rmFlag to be false");
            robustnessValue = 3;
            break;

        case FACChannelParameters::RobustnessMode::E:
            if(!rmFlag)
                throw std::invalid_argument("SDCSerializer::build: FACChannelParameters Robustness Mode E requires rmFlag to be true");
            robustnessValue = 0;
            break;
    }

    std::uint32_t field = 0;
    BitIO::setField(field, FACChannelParameters::Layout::BaseEnhancement, fac.enhancementLayer ? 1u : 0u);
    BitIO::setField(field, FACChannelParameters::Layout::RobustnessMode, robustnessValue);
    BitIO::setField(field, FACChannelParameters::Layout::RMFlag, rmFlag ? 1u : 0u);
    BitIO::setField(field, FACChannelParameters::Layout::SpectrumOccupancy, static_cast<std::uint8_t>(fac.spectrumOccupancy));
    BitIO::setField(field, FACChannelParameters::Layout::InterleaverDepth, fac.interleaverDepth ? 1u : 0u);
    BitIO::setField(field, FACChannelParameters::Layout::MSCMode, static_cast<std::uint8_t>(fac.mscMode));
    BitIO::setField(field, FACChannelParameters::Layout::SDCMode, fac.sdcMode ? 1u : 0u);
    BitIO::setField(field, FACChannelParameters::Layout::NumberOfServices, fac.numberOfServices);
    BitIO::setField(field, FACChannelParameters::Layout::RFA, 0u);
    BitIO::setField(field, FACChannelParameters::Layout::RFU, 0u);


    BitIO data;

    // 20 bits -> 3 bytes
    data.writeByte(static_cast<std::uint8_t>((field >> 16) & 0xFF));
    data.writeByte(static_cast<std::uint8_t>((field >> 8) & 0xFF));
    data.writeByte(static_cast<std::uint8_t>(field & 0xFF));


    return data;
}

/*
BitIO diramo::SDCSerializer::build(const OtherServices& other) {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.12 Alternative frequency signalling: Other services data entity - type 11

    // TODO!!!!!!
}
*/
BitIO diramo::SDCSerializer::build(const LanguageAndCountry& languageAndCountry) {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.13 Language and country data entity - type 12

    if(languageAndCountry.shortId > 3)
        throw std::invalid_argument("SDCSerializer::build: LanguageAndCountry shortId exceeds 2 bits");


    if(languageAndCountry.rfu != 0)
        throw std::invalid_argument("SDCSerializer::build: LanguageAndCountry rfu must be zero");

    auto validChar = [](char c) {
        return (c >= 'a' && c <= 'z') || c == '-';
    };

    for(char c : languageAndCountry.languageCode) {
        if(!validChar(c))
            throw std::invalid_argument("SDCSerializer::build: invalid language code character");
    }

    for(char c : languageAndCountry.countryCode) {
        if(!validChar(c))
            throw std::invalid_argument("SDCSerializer::build: invalid country code character");
    }


    BitIO data;

    std::uint64_t field = 0;

    BitIO::setField(field,LanguageAndCountry::Layout::ShortId,languageAndCountry.shortId);
    BitIO::setField(field, LanguageAndCountry::Layout::RFU,0u);


    const std::uint32_t language =
        (static_cast<std::uint32_t>(static_cast<std::uint8_t>(languageAndCountry.languageCode[0])) << 16) |
        (static_cast<std::uint32_t>(static_cast<std::uint8_t>(languageAndCountry.languageCode[1])) << 8) |
        static_cast<std::uint32_t>(static_cast<std::uint8_t>(languageAndCountry.languageCode[2]));


    const std::uint16_t country = static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(static_cast<std::uint8_t>(languageAndCountry.countryCode[0])) << 8) |
        static_cast<std::uint16_t>( static_cast<std::uint8_t>(languageAndCountry.countryCode[1])));


    BitIO::setField(field, LanguageAndCountry::Layout::LanguageCode, language);
    BitIO::setField(field, LanguageAndCountry::Layout::CountryCode,   country);

    data.writeBits(field, LanguageAndCountry::FixedLayoutBits);

    return data;
    
}

BitIO diramo::SDCSerializer::build(const DetailedRegionDefinition& region) {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.14 Alternative frequency signalling: detailed region definition data entity - type 13

    // maybe I should rethink this
    // but for now it's fine

    if(region.regionId == 0 || region.regionId > 15)
        throw std::invalid_argument("SDCSerializer::build: DetailedRegionDefinition invalid regionId");

    if(region.squares.empty() || region.squares.size() > 16)
        throw std::invalid_argument("SDCSerializer::build: DetailedRegionDefinition squares count must be between 1 and 16");

    
    //std::vector<std::uint8_t> bytes;
    BitIO data;
    data.writeBits(region.regionId, 4); // 4 bits for regionId


    for (const auto& square : region.squares) {
        // 48 bit square

        std::uint64_t squareField = 0;
        BitIO::setField(squareField, DetailedRegionDefinition::Square::Layout::RFU, 0u);
        BitIO::setField(squareField, DetailedRegionDefinition::Square::Layout::Latitude, static_cast<std::uint16_t>(square.latitude) & 0x0FFFu); // 12 bits
        BitIO::setField(squareField, DetailedRegionDefinition::Square::Layout::Longitude, static_cast<std::uint16_t>(square.longitude) & 0x1FFFu); // 13 bits
    
        if(square.latitudeExtent > 2047)
            throw std::out_of_range("SDCSerializer::build: DetailedRegionDefinition square latitudeExtent is out of range");
        
        if(square.longitudeExtent > 2047)
            throw std::out_of_range("SDCSerializer::build: DetailedRegionDefinition square longitudeExtent is out of range");
    
        BitIO::setField(squareField, DetailedRegionDefinition::Square::Layout::LatitudeExtent, square.latitudeExtent);
        BitIO::setField(squareField, DetailedRegionDefinition::Square::Layout::LongitudeExtent, square.longitudeExtent);

        data.writeBits(squareField, DetailedRegionDefinition::Square::FixedLayoutBits);
        
        }

        return data;
}

BitIO diramo::SDCSerializer::build(const PacketStreamFECParameters& fec) {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.15 Packet stream FEC parameters data entity - type 14


    if (fec.streamId > 3)
        throw std::out_of_range("SDCSerializer::build: PacketStreamFECParameters Stream Id exceeds 2 bits");

    if (fec.rfu != 0)
        throw std::invalid_argument( "SDCSerializer::build: PacketStreamFECParameters rfu must be zero");


    if (fec.R < 1 || fec.R > 180)
        throw std::out_of_range("SDCSerializer::build: PacketStreamFECParameters R outside valid range (1-180)");

    if (fec.C < 1 || fec.C > 239)
        throw std::out_of_range("SDCSerializer::build: PacketStreamFECParameters C outside valid range (1-239)");

    if (fec.packetLength < 1)
        throw std::out_of_range("SDCSerializer::build:PacketStreamFECParameters packet length outside valid range (1-255)");


    BitIO data;

    std::uint32_t field = 0;
    
    BitIO::setField(field, PacketStreamFECParameters::Layout::StreamId,fec.streamId);
    BitIO::setField(field,PacketStreamFECParameters::Layout::RFU, 0u);
    BitIO::setField(field, PacketStreamFECParameters::Layout::R, fec.R);
    BitIO::setField(field, PacketStreamFECParameters::Layout::C, fec.C);
    BitIO::setField(field, PacketStreamFECParameters::Layout::PacketLength, fec.packetLength);

    data.writeBits(field, PacketStreamFECParameters::FixedLayoutBits);

    return data;

    
}
/*
BitIO diramo::SDCSerializer::build(const Extension& extension) {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.16 Extension data entity - type 15
    // TODO: SDC.hpp!!!
}
*/

BitIO diramo::SDCSerializer::buildSDC(const SDC& sdc) {
    if(sdc.AFSIndex > 15)
        throw std::invalid_argument("SDCSerializer::buildSDC: AFSIndex exceeds 4 bits");

    using CRC16boost = boost::crc_optimal<16, 0x1021, 0xFFFF, 0xFFFF, false, false>;

    CRC16boost crc;

    //const std::uint8_t afsIndex = sdc.AFSIndex & 0x0F;
    const std::uint8_t afsIndex = sdc.AFSIndex;

    crc.process_byte(afsIndex);

    if(!sdc.data.empty()){
        crc.process_bytes(sdc.data.data(), sdc.data.size());
    }

    const std::uint16_t crcValue = crc.checksum();

    BitIO data;
    data.writeBits(0, 4); // RFU
    data.writeBits(afsIndex, 4);
    data.writeBytes(sdc.data);
    data.writeBits(crcValue, 16);

    return data;
}

BitIO diramo::SDCSerializer::buildEntity(
    SDCDataEntity::Type type,
    bool versionFlag,
    const BitIO& body)
{
    const std::size_t bodyBits = body.bitSize();

    if(bodyBits < 4)
        throw std::invalid_argument("SDCSerializer::buildEntity: body must be at least 4 bits");

    if((bodyBits - 4) % 8 != 0)
        throw std::invalid_argument("SDCSerializer::buildEntity: body length after initial 4 bits must be byte aligned");

    const std::size_t bodyLength = (bodyBits - 4) / 8;

    if(bodyLength > 0x7F)
        throw std::invalid_argument("SDCSerializer::buildEntity: body length exceeds 7 bits");

    const auto typeValue = static_cast<std::uint8_t>(type);

    if(typeValue > 0x0F)
        throw std::invalid_argument("SDCSerializer::buildEntity: type value exceeds 4 bits");

    BitIO entity;

    entity.writeBits(static_cast<std::uint8_t>(bodyLength), 7);
    entity.writeBits(versionFlag ? 1 : 0, 1);
    entity.writeBits(typeValue, 4);

    // oh boy... 
    // writeBits(BitIO) assumed that BitIO is always bit aligned..
    // WRONG!!!
    // check BitIO.cpp for fix
    entity.writeBits(body);

    return entity;
}
