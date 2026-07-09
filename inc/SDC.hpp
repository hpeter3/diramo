/*
 * SDC.hpp
 * Author: Peter Adam Homolya
 *  Purpose: Representation of SDC (ETSI ES 201 980 V4.3.1)
 * SPDX-License-Identifier: <TODO>
*/

#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <optional>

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

    enum class TextDirection : std::uint8_t {
        LeftToRight, // default
        RightToLeft
    };

    /*
     * TODO!
     * Maybe TextControl could go here as well
    */

    //"this field contains the short Id
    // that relates the information to the Service Id provided by the FAC."
    std::uint8_t shortId;       // 2 bits (0..3)
    std::uint8_t rfu;           // 2 bits, should always be zero.
    std::string label;          // variable length up to 64 bytes, UTF-8, at least one displayable character, max 16
};

struct ConditionalAccess {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.3 Conditional access parameters data entity - type 2

    std::uint8_t shortId;       // 2 bits

    /*
     * Audio CA flag: this 1-bit flag indicates whether the conditional access parameters refer to an audio stream as follows:
     * 0: Parameters do not refer to an audio stream.
     * 1: Parameters refer to an audio stream.
     * NOTE 1: In case of a data service this flag will be 0.
    */
    bool audioCA;

    /*
     * Data CA flag: this 1-bit flag indicates whether the conditional access parameters refer to a data stream/sub-stream as follows:
     * 0: Parameters do not refer to a data stream/sub-stream.
     * 1: Parameters refer to a data stream/sub-stream.
     * NOTE 2: In case of an audio service that does not have a data stream/sub-stream this flag will be 0.
     * NOTE 3: In case of an audio service with data stream(s)/sub-stream(s) all use the same CA system.
    */
    bool dataCA;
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
        // Bit i corresponds to Short Id i.
        // (Bit 3 is MSB, Bit 0 is LSB.)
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
    std::uint8_t dayCode;

    // Minutes since midnight UTC.
    // Valid range: 0-1439.
    std::uint16_t startTime;

    // Duration in minutes.
    // Valid range: 1-16383.
    std::uint16_t duration;
};

struct ApplicationInformation {};
struct AnnouncementSupportAndSwitching {};
struct RegionDefinition {};
struct TimeAndDate {};
struct AudioInformation {};
struct FACChannelParameters {};
struct OtherServices {};
struct LanguageAndCountry {};
struct DetailedRegionDefinition {};
struct PacketStreamFECParameters {};
struct Extension {};