/*
 * SDC.hpp
 * Author: Peter Adam Homolya
 * Purpose: Representation of SDC (ETSI ES 201 980 V4.3.1)
 * SPDX-License-Identifier: <TODO>
*/

#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <optional>

// TODO: names might be too descriptive:
// ScheduleDefinition could be just Type4 or something like that

//TODO: namespace this whole thing?

struct SDC {
    //AFS_index,    // 4 bits
    //data_field,   // n bytes
    //CRC,          //16 bits --> CRC16-CCIT
    //padding       //k bits
    /*
    On padding see: ETSI ES 201 980 6.4.2 end:
      "The padding field contains 0 bits to 7 bits to complete the transmission super frame. The value of k depends on the
      robustness mode, SDC mode and spectrum occupancy. The padding bits shall be set to zero. These bits shall be ignored
      by the receiver."
    TODO!
    */
    
    
    std::uint8_t AFSIndex;
    std::vector<std::uint8_t> data;
    std::uint16_t crc;
    
    // ETSI ES 201 980 6.4.2
    // Table 21: Length of SDC data field
    // TODO: Maybe enum classes like:
    // enum class RobustnessMode (only A,B,C,D)
    // enum class SDCMode (0 or 1)
    // enum class SpectrumOccupancy (0,1,2,3,4,5)
    // constexpr DataFieldLUT [4][2][6]

    //or just a matrix :^)

    enum class DataFieldLength : std::uint8_t {
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_0 = 37,
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_1 = 43,
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_2 = 85,
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_3 = 97,
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_4 = 184,
        RobustnessMode_A_SDCMode_0_SpectrumOccupancy_5 = 207,

        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_0 = 17,
        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_1 = 20,
        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_2 = 41,         
        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_3 = 47,
        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_4 = 91,
        RobustnessMode_A_SDCMode_1_SpectrumOccupancy_5 = 102,

        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_0 = 28,
        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_1 = 33,
        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_2 = 66,
        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_3 = 76,
        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_4 = 143,
        RobustnessMode_B_SDCMode_0_SpectrumOccupancy_5 = 161,

        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_0 = 13,
        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_1 = 15,
        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_2 = 32,
        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_3 = 37,
        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_4 = 70,
        RobustnessMode_B_SDCMode_1_SpectrumOccupancy_5 = 79,

        RobustnessMode_C_SDCMode_0_SpectrumOccupancy_3 = 68,
        RobustnessMode_C_SDCMode_0_SpectrumOccupancy_5 = 147,

        RobustnessMode_C_SDCMode_1_SpectrumOccupancy_3 = 32,
        RobustnessMode_C_SDCMode_1_SpectrumOccupancy_5 = 72,

        RobustnessMode_D_SDCMode_0_SpectrumOccupancy_3 = 33,
        RobustnessMode_D_SDCMode_0_SpectrumOccupancy_5 = 78,

        RobustnessMode_D_SDCMode_1_SpectrumOccupancy_3 = 15,
        RobustnessMode_D_SDCMode_1_SpectrumOccupancy_5 = 38,

        // DRM Mode E
        // RobustnessMode_E_SDCMode_0_SpectrumOccupancy_0 = 113,
        // RobustnessMode_E_SDCMode_1_SpectrumOccupancy_0 = 55
    };

};

struct SDCDataEntity{
  // ETSI ES 201 980 6.4.3.0 - 6.4.3.16.2

    enum class VersionMechanism : std::uint8_t {
        Reconfiguration,
        List,
        Unique
    };

    enum class Type : std::uint8_t {
        MultiplexDescription                = 0,    // 6.4.3.1
        Label                               = 1,    // 6.4.3.2
        ConditionalAccess                   = 2,    // 6.4.3.3
        MFNInformation                      = 3,    // 6.4.3.4 AFS: Multiple frequency network information
        ScheduleDefinition                  = 4,    // 6.4.3.5 AFS: Schedule definition
        ApplicationInformation              = 5,    // 6.4.3.6
        AnnouncementSupportAndSwitching     = 6,    // 6.4.3.7
        RegionDefinition                    = 7,    // 6.4.3.8 AFS: Region definition
        TimeAndDate                         = 8,    // 6.4.3.9
        AudioInformation                    = 9,    // 6.4.3.10
        FACChannelParameters                = 10,    // 6.4.3.11
        OtherServices                       = 11,    // 6.4.3.12
        LanguageAndCountry                  = 12,    // 6.4.3.13
        DetailedRegionDefinition            = 13,    // 6.4.3.14
        PacketStreamFECParameters           = 14,    // 6.4.3.15
        Extension                           = 15    // 6.4.3.16
    };


    struct Header {
        std::uint8_t bodyLength;    // 7 bits
        bool versionFlag;           // 1 bit
        Type type;                  // 4 bits
    };


    Header header;
    std::vector<std::uint8_t> body;

};

// The next few structs will be the 16 Types from 6.4.3.1 to 6.4.3.16
struct MultiplexDescription {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.1 Multiplex description data entity - type 0


    // hmm I need to review this
    // struct or something else
    struct StreamDescription {
        std::uint16_t dataLengthPartA; // 12 bits
        std::uint16_t dataLengthPartB; // 12 bits
    };

    std::uint8_t protectionLevelPartA; // 2 bits
    std::uint8_t protectionLevelPartB; // 2 bits

    StreamDescription stream[4]; // 1 + 3 optional streams

    std::uint8_t numberOfStreams; // 1..4
};

struct Label {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.2 Label data entity - type 1

    // clause 6.7.2
    struct TextControl {
        enum class BaseDirection : std::uint8_t {
            LeftToRight,
            RightToLeft
        };

        bool bidi                   = false;
        BaseDirection baseDirection = BaseDirection::LeftToRight;
        bool contextual             = false;
        bool combining              = false;
    };

    std::uint8_t shortId    = 0;
    std::uint8_t rfu        = 0;
    std::string label;          // variable length up to 64 bytes, UTF-8, at least one displayable character, max 16
};

struct ConditionalAccess {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.3 Conditional access parameters data entity - type 2

    std::uint8_t shortId    = 0;       // 2 bits
    bool audioCA            = false;
    bool dataCA             = false;
    std::vector<std::uint8_t> systemSpecificInformation;
};

//TODO!
struct MFNInformation {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.4 Alternative frequency signalling: Multiple frequency network information data entity - type 3

    // NOTE: Table 22: Type 3 flag combinations
    bool synchronousMultiplex; // 0: mux i snot synchronous, 1: mux is synchronous
    bool enhancementLayer; // 0: base layer, 1: enchancement layer
    bool serviceRestriction;

    bool regionScheduleRestriction;

    struct ServiceRestriction {
        std::uint8_t shortIdFlags;    // lower 4 bits used
    };

    std::optional<ServiceRestriction> services;

    // Present only when regionScheduleRestriction is true.
    struct RegionSchedule {
        // 0 = unspecified
        // 1 to 15 = valid Region Id
        std::uint8_t regionId;

        // 0 = unspecified
        // 1 to 15 = valid Schedule Id
        std::uint8_t scheduleId;
    };

    std::optional<RegionSchedule> regionSchedule;

    struct Frequency {
        enum class Multiplier : std::uint8_t {
            x1,
            x10
        };

        Multiplier multiplier;

        // frequency in kHz.
        // Serializer converts to/from the 15-bit coded value.
        std::uint32_t frequencykHz;

        //rfa (if present)!
    };

    // ETSI: 1 to 16 entries!!
    std::vector<Frequency> frequencies;

};

struct ScheduleDefinition {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.5 Alternative frequency signalling:
    // Schedule definition data entity - type 4

    // 1 to 15 (0 is reserved for "unspecified")
    std::uint8_t scheduleId;


    /* Day Code: this field indicates which days the frequency schedule (the following Start Time and Duration) applies to.
     * The msb indicates Monday, the lsb Sunday. Between one and seven bits may be set to 1.
     *
     * Bit mask of days on which the schedule applies.
     *
     * Bit 6 (MSB): Monday
     * Bit 5: Tuesday
     * Bit 4: Wednesday
     * Bit 3: Thursday
     * Bit 2: Friday
     * Bit 1: Saturday
     * Bit 0 (LSB): Sunday
     *
     * At least one bit shall be set.
    */
    std::uint8_t dayCode = 0;

    // Minutes since midnight UTC.
    // Valid range: 0-1439.
    std::uint16_t startTime = 0;

    // Duration in minutes.
    // Valid range: 1-16383.
    std::uint16_t duration = 1;
};

struct ApplicationInformation {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.6 Application information data entity - type 5

    enum class PacketMode : std::uint8_t {
        Synchronous = 0,
        Packet      = 1
    };

    enum class DataUnitIndicator : std::uint8_t {
        SinglePackets = 0,
        DataUnits     = 1
    };

    struct StreamDescriptor {
        bool enhancementFlag = false;
        std::uint8_t applicationDomain = 0;   // 3 bits
    };

    struct PacketDescriptor {
        DataUnitIndicator dataUnitIndicator = DataUnitIndicator::SinglePackets;
        std::uint8_t packetId           = 0;        // 2 bits
        bool enhancementFlag            = false;
        std::uint8_t applicationDomain  = 0;        // 3 bits -> ETSI TS 101 968 4.3.1
        std::uint8_t packetLength       = 1;        // 1-255
    };

    std::uint8_t shortId = 0;                  // 2 bits
    std::uint8_t streamId = 0;                 // 2 bits

    PacketMode packetMode = PacketMode::Synchronous;

    StreamDescriptor streamDescriptor;
    PacketDescriptor packetDescriptor;

    std::vector<std::uint8_t> applicationData;

};

struct AnnouncementSupportAndSwitching {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.7 Announcement support and switching data entity - type 6

    enum class AnnouncementType : std::uint8_t {
        Travel              = 0,
        NewsFlash           = 1,
        WeatherFlash        = 2,
        WarningAlarm        = 3,
        WarningAlarmTest    = 4,
        Reserved5           = 5,
        Reserved6           = 6,
        Reserved7           = 7,
        Reserved8           = 8,
        Reserved9           = 9
    };

    std::uint8_t shortIdFlags               = 0;
    bool otherService                       = false;
    std::uint8_t shortIdOrAnnouncementId    = 0;
    std::uint16_t supportFlags              = 0;
    std::uint16_t switchingFlags            = 0;

    // TODO: verifying that this is correct or not
    // static constexpr vs const here
    /*
    static constexpr uint16_t Travel           = 1u << 0;
    static constexpr uint16_t NewsFlash        = 1u << 1;
    static constexpr uint16_t WeatherFlash     = 1u << 2;
    static constexpr uint16_t WarningAlarm     = 1u << 3;
    static constexpr uint16_t WarningAlarmTest = 1u << 4;

    bool supports(AnnouncementType type) const {
        return supportFlags & (1u << static_cast<uint8_t>(type));
    }

    bool active(AnnouncementType type) const {
        return switchingFlags & (1u << static_cast<uint8_t>(type));
    }
    */
};
struct RegionDefinition {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.8 Alternative frequency signalling: Region definition data entity - type 7

};
struct TimeAndDate {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.9 Time and date information data entity - type 8

    std::uint32_t mjd                   = 0;        // Modified Julian Date (17 bits) :^)
    std::uint8_t utcHour                = 0;        // 0-23, duh
    std::uint8_t utcMinute              = 0;        // 0-59
    bool hasLocalTimeOffset             = false;    // Optional Local Time Offset
    bool localTimeOffsetNegative        = false;
    std::uint8_t localTimeOffsetValue   = 0;
    std::uint8_t rfu = 0; // 2bits

    // returns the offset in minutes
    // +1:30 = 90 (or should be at least :D)
    int localTimeOffsetMinutes() const {
        if (!hasLocalTimeOffset)
            return 0;

        int minutes = static_cast<int>(localTimeOffsetValue) * 30;
        return localTimeOffsetNegative ? -minutes : minutes;
    }


    bool isValid() const {
        return utcHour < 24 && utcMinute < 60 &&mjd <= 131071; // 17-bit maximum
    }

};
struct AudioInformation {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.10 Audio information data entity - type 9

    // This one's going to be tricky since we aren't using this
    // at least for now
};
struct FACChannelParameters {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.11 FAC channel parameters data entity - type 10

    //TODO:
    // RobustnessMode + mscMode + spectrumOccupancy might be enums or a LUT instead, this is just a placeholder for now
    /*
    enum class RobustnessMode : std::uint8_t {
        A,
        B,
        C,
        D,
        E
    };*/
    //RobustnessMode robustnessMode = RobustnessMode::A;

    bool baseEnhancementFlag        = false;    // 1 bit
    bool rmFlag                     = false;    // 1 bit
    //std::uint8_t spectrumOccupancy  = 0;        // 3 bits
    bool interleaverDepthFlag       = false;    // 1 bit
    //std::uint8_t mscMode            = 0;        // 2 bits, this might be an enum later
    std::uint8_t sdcMode            = 0;        // 1 bit
    std::uint8_t numberOfServices   = 0;        // 4 bits
    std::uint8_t rfa                = 0;        // 4 bits
    std::uint8_t rfu                = 0;        // 1 bit

};

struct OtherServices {
    // ETSI ES 201 980 V4.3.1


};
struct LanguageAndCountry {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.13 Language and country data entity - type 12

    std::uint8_t shortId = 0;
    std::uint8_t rfu = 0;

    // ISO 639-2
    // like: "hun", "eng"
    // Unspecified: "---"
    std::string languageCode; // 24 bits, don't care about it for now :)

    // ISO 3166
    // like: "hu", "gb"
    // Unspecified: "--"
    std::string countryCode; // 16 bits

    bool isValid() const {
        return languageCode.size() == 3 &&countryCode.size() == 2;
    }

};

struct DetailedRegionDefinition {
    // ETSI ES 201 980 V4.3.1


    std::uint8_t regionId = 1;

    struct Square {
        std::uint8_t rfu                = 0;    // 1 bit, idk if a bool is a better choice here
        std::int16_t latitude           = 0;    // might be negative!
        std::int16_t longitude          = 0;    // same thing
        std::uint16_t latitudeExtend    = 0;
        std::uint16_t longitudeExtend   = 0;

    };
    std::vector<Square> squares;

    //TODO, but might not be needed
    /*
    bool isValid() const {

    }*/
};

struct PacketStreamFECParameters {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.15 Packet stream FEC parameters data entity - type 14

    std::uint8_t streamId       = 0;    // 2 bits
    std::uint8_t rfu            = 0;    // 2 bits
    std::uint8_t R              = 1;    // 1-180
    std::uint8_t C              = 1;    // 1-239
    std::uint8_t packetLength   = 1;    // 1-255

    // this might be useful in the future
    bool isValid() const {
        return streamId <= 3 && rfu == 0 && R >= 1 && R <= 180 && C >= 1 && C <= 239 && packetLength >= 1;
    }
};

struct Extension {
    // ETSI ES 201 980 V4.3.1


};
