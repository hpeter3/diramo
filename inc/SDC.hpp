/*
 * SDC.hpp
 * Author: Peter Adam Homolya
 * Purpose: Representation of SDC (ETSI ES 201 980 V4.3.1)
 * SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <optional>
#include <variant>
#include <array>
#include "../src/util/LayoutHelper.hpp"

namespace diramo{

// well this version is much better imo, took me a while to figure it out 
// Type15 is still incomplete tho

// unsigned vs uint ....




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
    
    struct Layout {
        static constexpr LayoutHelper AFSIndex = {0, 4};
    };
    
    std::uint8_t AFSIndex = 0;
    std::vector<std::uint8_t> data;
    std::uint16_t crc = 0;
    enum class RobustnessMode : std::uint8_t {
        A,
        B,
        C,
        D,
        E
    };

    enum class SDCMode : std::uint8_t {
        Mode0,
        Mode1
    };

    enum class SpectrumOccupancy : std::uint8_t {
        SO0,
        SO1,
        SO2,
        SO3,
        SO4,
        SO5
    };
};
struct DataFieldLength {
    // ETSI ES 201 980 6.4.2
    // Table 21: Length of SDC data field
    static constexpr std::size_t RobustnessModes     = 5;
    static constexpr std::size_t SDCModes            = 2;
    static constexpr std::size_t SpectrumOccupancies = 6;
    static constexpr std::uint16_t Invalid           = 0; // make it trivial to understand tbdesu
    inline static constexpr std::uint16_t Table21 [RobustnessModes][SDCModes][SpectrumOccupancies]= {
        // Mode A
        {
        //  SO0, SO1, SO2, SO3, SO4, SO5 
            {37, 43, 85, 97, 184, 207}, // SDC mode 0
            {17, 20, 41, 47, 91, 102}   // SDC mode 1
        },

        // Mode B
        {
            {28, 33, 66, 76, 143, 161},
            {13, 15, 32, 37, 70, 79}
        },

        // Mode C
        {
            {Invalid, Invalid, Invalid, 68, Invalid, 147}, 
            {Invalid, Invalid, Invalid, 32, Invalid, 72}
        },

        // Mode D
        {
            {Invalid, Invalid, Invalid, 33, Invalid, 78},
            {Invalid, Invalid, Invalid, 15, Invalid, 38}
        },

        // Mode E
        {
            {113, Invalid, Invalid, Invalid, Invalid, Invalid},
            {55, Invalid, Invalid, Invalid, Invalid, Invalid}
        }
    };
    static constexpr std::uint16_t get(SDC::RobustnessMode robustness, SDC::SDCMode mode, SDC::SpectrumOccupancy occupancy) {
        return Table21 [static_cast<unsigned>(robustness)][static_cast<unsigned>(mode)][static_cast<unsigned>(occupancy)];
    }
};

struct SDCDataEntity{
  // ETSI ES 201 980 6.4.3.0 - 6.4.3.16.2

    enum class VersionMechanism : std::uint8_t {
        Reconfiguration,
        List,
        Unique
    };

    // std::variant?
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

        //The data field is filled with data entities. Every data entity has a 12-bit header and a variable length body.
        static constexpr unsigned HeaderBits = 12;
        
        struct Layout {
            static constexpr LayoutHelper BodyLength{5,7};
            static constexpr LayoutHelper VersionFlag{4,1};
            static constexpr LayoutHelper Type{0,4};
        };
        std::uint8_t bodyLength = 0; // 7 bits
        bool versionFlag = false; // 1 bit
        Type type = Type::MultiplexDescription; // 4 bits
    };

    Header header;
    std::vector<std::uint8_t> body;

};

// The next few structs will be the 16 Types from 6.4.3.1 to 6.4.3.16
struct MultiplexDescription {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.1 Multiplex description data entity - type 0

    struct StreamDescription {
        struct Layout {
            static constexpr LayoutHelper DataLengthPartA{0, 12};
            static constexpr LayoutHelper DataLengthPartB{12, 12};
        };

        std::uint16_t dataLengthPartA = 0;
        std::uint16_t dataLengthPartB = 0;

        static constexpr unsigned BitLength = 24;
    };

    struct Layout {
        static constexpr LayoutHelper ProtectionLevelPartA{0, 2};
        static constexpr LayoutHelper ProtectionLevelPartB{2, 2};
    };

    std::uint8_t protectionLevelPartA = 0; // 2 bits
    std::uint8_t protectionLevelPartB = 0; // 2 bits

    //StreamDescription stream[4]; // 1 + 3 optional streams
    std::vector<StreamDescription> streams; // 1 + 3 optional streams
};

struct TextControl {
    // Not a Type on it's own but related to Label
    // clause 6.7.2

    struct Layout {
        static constexpr LayoutHelper Bidi{3,1};
        static constexpr LayoutHelper BaseDirection{2,1};
        static constexpr LayoutHelper Contextual{1,1};
        static constexpr LayoutHelper Combining{0,1};
        
    };
    enum class BaseDirection : std::uint8_t {
        LeftToRight,
        RightToLeft
    };

    bool bidi                   = false;
    BaseDirection baseDirection = BaseDirection::LeftToRight;
    bool contextual             = false;
    bool combining              = false;
};

struct Label {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.2 Label data entity - type 1

    struct Layout {
        static constexpr LayoutHelper ShortId{2, 2};
        static constexpr LayoutHelper RFU{0, 2};
    };
    static constexpr unsigned FixedLayoutBits = 4;


    std::uint8_t shortId    = 0;
    std::uint8_t rfu        = 0;
    std::optional<TextControl> textControl;
    std::string label;          // variable length up to 64 bytes, UTF-8, at least one displayable character, max 16
};

struct ConditionalAccess {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.3 Conditional access parameters data entity - type 2

    struct Layout {
        static constexpr LayoutHelper ShortId{2, 2};
        static constexpr LayoutHelper AudioCA{1, 1};
        static constexpr LayoutHelper DataCA{0, 1};
    };
    static constexpr unsigned FixedLayoutBits = 4;

    std::uint8_t shortId    = 0;       // 2 bits
    bool audioCA            = false;
    bool dataCA             = false;
    std::vector<std::uint8_t> systemSpecificInformation;
};

//TODO!
struct MFNInformation {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.4 Alternative frequency signalling: Multiple frequency network information data entity - type 3

    struct Layout {
        static constexpr LayoutHelper SynchronousMultiplex{3, 1};
        static constexpr LayoutHelper EnhancementLayer{2, 1};
        static constexpr LayoutHelper ServiceRestriction{1, 1};
        static constexpr LayoutHelper RegionScheduleRestriction{0, 1};
    };
    static constexpr unsigned FixedLayoutBits = 4;

    // NOTE: Table 22: Type 3 flag combinations
    bool synchronousMultiplex      = false; // 0: mux i snot synchronous, 1: mux is synchronous
    bool enhancementLayer          = false; // 0: base layer, 1: enchancement layer
    bool serviceRestriction        = false;
    bool regionScheduleRestriction = false;

    // named ServiceRestrictionField to avoid confusion with serviceRestriction flag
    struct ServiceRestrictionField {
        struct Layout {
            static constexpr LayoutHelper ShortIdFlags{4, 4};
            static constexpr LayoutHelper RFA{0, 4};
        };

        std::uint8_t shortIdFlags = 0;
        std::uint8_t rfa = 0;
    };

    // 
    std::optional<ServiceRestrictionField> services;

    // Present only when regionScheduleRestriction is true.
    struct RegionSchedule {
        struct Layout {
            static constexpr LayoutHelper RegionId{4, 4};
            static constexpr LayoutHelper ScheduleId{0, 4};
        };
        // 0 = unspecified
        // 1 to 15 = valid Region Id
        std::uint8_t regionId = 0;

        // 0 = unspecified
        // 1 to 15 = valid Schedule Id
        std::uint8_t scheduleId = 0;
    };

    std::optional<RegionSchedule> regionSchedule;

    struct Frequency {
        struct Layout {
            static constexpr LayoutHelper Multiplier{15, 1};
            static constexpr LayoutHelper FrequencyValue{0, 15};  
        };
        enum class Multiplier : std::uint8_t {
            x1 = 0,
            x10 = 1
        };

        Multiplier multiplier = Multiplier::x1;

        // frequency in kHz.
        // Serializer converts to/from the 15-bit coded value.
        std::uint32_t frequencykHz = 0;

        //rfa (if present)!
    };

    // ETSI: 1 to 16 entries!!
    std::vector<Frequency> frequencies;
    //TODO: isValid

};

struct ScheduleDefinition {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.5 Alternative frequency signalling:
    // Schedule definition data entity - type 4


    // 35-32 = scheduleId
    // 31-25 = dayCode
    // 24-14 = startTime
    // 13-0  = duration
    struct Layout {
        static constexpr LayoutHelper ScheduleId{32,4};
        static constexpr LayoutHelper DayCode{25,7};
        static constexpr LayoutHelper StartTime{14,11};
        static constexpr LayoutHelper Duration{0,14};

    };
    static constexpr unsigned FixedLayoutBits = 36;

    // 1 to 15 (0 is reserved for "unspecified")
    std::uint8_t scheduleId = 1;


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
    std::uint8_t dayCode    = 0;
    std::uint16_t startTime = 0;
    std::uint16_t duration  = 1;
};

struct ApplicationInformation {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.6 Application information data entity - type 5

    enum class PacketMode : std::uint8_t {
        Synchronous = 0,
        Packet      = 1
    };

    struct Layout {
        static constexpr LayoutHelper ShortId{3,2}; // 12,2
        static constexpr LayoutHelper StreamId{1,2}; // 10,2
        static constexpr LayoutHelper PacketMode{0,1}; // 9,1
    };

    static constexpr unsigned FixedLayoutBits = 5;

    struct StreamDescriptor {
        // Packet mode = 0
        struct Layout {
            static constexpr LayoutHelper RFA{4,3};
            static constexpr LayoutHelper EnhancementFlag{3,1};
            static constexpr LayoutHelper ApplicationDomain{0,3};
        };
        static constexpr unsigned FixedLayoutBits = 7;

        std::uint8_t rfa                = 0;        // 3 bits!!!
        bool enhancementFlag            = false;    // 1 bit
        std::uint8_t applicationDomain  = 0;        // 3 bits 
    };

    struct PacketDescriptor {
        // Packet mode = 1

        enum class DataUnitIndicator : std::uint8_t {
            SinglePackets = 0,
            DataUnits     = 1
        };

        struct Layout {
            static constexpr LayoutHelper DataUnitIndicator{14,1};
            static constexpr LayoutHelper PacketId{12,2};
            static constexpr LayoutHelper EnhancementFlag{11,1};
            static constexpr LayoutHelper ApplicationDomain{8,3};
            static constexpr LayoutHelper PacketLength{0,8};
        };
        
        static constexpr unsigned FixedLayoutBits = 15;

        DataUnitIndicator dataUnitIndicator = DataUnitIndicator::SinglePackets; // 1 bit
        std::uint8_t packetId               = 0;        // 2 bits
        bool enhancementFlag                = false;    // 1 bit
        std::uint8_t applicationDomain      = 0;        // 3 bits
        std::uint8_t packetLength           = 1;        // 8 bits
    };

    std::uint8_t shortId = 0;  // 2 bits
    std::uint8_t streamId = 0; // 2 bits

    PacketMode packetMode = PacketMode::Synchronous;

    std::variant<StreamDescriptor, PacketDescriptor> descriptor;

    std::vector<std::uint8_t> applicationData;

};

struct AnnouncementSupportAndSwitching {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.7 Announcement support and switching data entity - type 6

    struct Layout {

        // MSB
        // 27-24 = Short Id flags
        // 23    = Same Multiplex / Other Service flag
        // 22-21 = Short Id / Announcement Id
        // 20    = rfa
        // 19-10 = Announcement support flags
        // 9-0   = Announcement switching flags
        static constexpr LayoutHelper ShortIdFlags{24,4};
        static constexpr LayoutHelper SameMultiplexOtherService{23,1};
        static constexpr LayoutHelper ShortIdAnnouncementId{21,2};
        static constexpr LayoutHelper RFA{20,1};
        static constexpr LayoutHelper AnnouncementSupportFlags{10,10};
        static constexpr LayoutHelper AnnouncementSwitchingFlags{0,10};

    };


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

    struct AnnouncementFlagSet {
        std::uint16_t bits = 0;

        bool isSet(AnnouncementType type) const {
            //return (bits & (1U << static_cast<unsigned>(type)));

            // thanks VSCode :^)
            const auto mask = static_cast<std::uint16_t>(1U << static_cast<unsigned>(type));
            return (bits & mask) != 0;
        }

        void set(AnnouncementType type, bool value) {
            const auto mask = static_cast<std::uint16_t>(1U << static_cast<unsigned>(type));
            if (value) {
                bits |= mask;
            } else {
                bits &= ~mask;
            }
        }
    };

    std::uint8_t shortIdFlags               = 0;
    bool otherService                       = false;
    std::uint8_t shortIdOrAnnouncementId    = 0;

    std::uint8_t rfa = 0;   // 1bit
    AnnouncementFlagSet supportFlags;
    AnnouncementFlagSet switchingFlags;
    // validmask = 0x03FF

};
struct RegionDefinition {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.8 Alternative frequency signalling: Region definition data entity - type 7

    // TODO: may be incomplete
    struct Layout {
        static constexpr LayoutHelper RegionId{32,4};
        static constexpr LayoutHelper Latitude{24,8};
        static constexpr LayoutHelper Longitude{15,9};
        static constexpr LayoutHelper LatitudeExtent{8,7};
        static constexpr LayoutHelper LongitudeExtent{0,8};
    };
    static constexpr unsigned FixedLayoutBits = 36;

    std::uint8_t regionId = 1;
    std::int16_t latitude = 0; // -90 - +90
    std::int16_t longitude = 0; // -180 - +179
    std::uint16_t latitudeExtent = 0; 
    std::uint16_t longitudeExtent = 0;

    std::vector<std::uint8_t> cirafZones;

};

struct TimeAndDate {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.9 Time and date information data entity - type 8

    struct Layout {
        static constexpr LayoutHelper MJD{11,17};
        static constexpr LayoutHelper UTC{0,11};

    };
    static constexpr unsigned FixedLayoutBits = 28;


    std::uint32_t mjd                   = 0;        // Modified Julian Date (17 bits) :^)

    struct UTC {
        struct Layout {
            static constexpr LayoutHelper Hours{6,5};
            static constexpr LayoutHelper Minutes{0,6};
        };

        std::uint8_t hours = 0;
        std::uint8_t minutes = 0;

    };
    
    UTC utc;


    struct LocalTimeOffset {
        struct Layout {
            static constexpr LayoutHelper RFU{6,2};
            static constexpr LayoutHelper Sense{5,1};
            static constexpr LayoutHelper Value{0,5};
        };

        std::uint8_t rfu = 0;
        enum class Sense : std::uint8_t {
            Positive = 0,
            Negative = 1
        };
        Sense sense = Sense::Positive;
        std::uint8_t value = 0; // 0 -> 0h, 1 -> 0.5h, 2 -> 1h... 

    };

    std::optional<LocalTimeOffset> localTimeOffset;

};

struct AudioInformation {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.10 Audio information data entity - type 9

    // This one's going to be tricky since we aren't using this
    // at least for now
    // TODO: VERIFY!!!

    enum class AudioCoding : std::uint8_t {
        AAC = 0b00,
        Reserved1 = 0b01,
        Reserved2 = 0b10,
        XHE_AAC = 0b11
    };

    enum class AudioMode : std::uint8_t {
        Mono             = 0b00,
        ParametricStereo = 0b01,
        Stereo           = 0b10,
        Reserved         = 0b11       

    };

    //AAC, xHE-AAC is different
    // not relevant yet, but may be relevant in the future
    enum class SamplingRate : std::uint8_t {
        Reserved0 = 0b000,
        Rate12kHz = 0b001,
        Reserved2 = 0b010,
        Rate24kHz = 0b011,
        Reserved4 = 0b100,
        Rate48kHz = 0b101,
        Reserved6 = 0b110,
        Reserved7 = 0b111
    };
    
    struct Layout {
        static constexpr LayoutHelper ShortId{18,2};
        static constexpr LayoutHelper StreamId{16,2};
        static constexpr LayoutHelper AudioCoding{14,2};
        static constexpr LayoutHelper SBRFlag{13,1};
        static constexpr LayoutHelper AudioMode{11,2};
        static constexpr LayoutHelper AudioSamplingRate{8,3};
        static constexpr LayoutHelper TextFlag{7,1};
        static constexpr LayoutHelper EnhancementFlag{6,1};
        static constexpr LayoutHelper CoderField{1,5};
        static constexpr LayoutHelper RFA{0,1};
    };
    static constexpr unsigned FixedLayoutBits = 20;

    std::uint8_t shortId = 0; // 2 bits
    std::uint8_t streamId = 0; // 2 bits

    AudioCoding audioCoding = AudioCoding::AAC;

    bool sbrFlag = false;
    AudioMode audioMode = AudioMode::Mono;
    SamplingRate audioSamplingRate = SamplingRate::Reserved0;
    bool textFlag = false;
    bool enhancementFlag = false;

    struct CoderField {
        enum class MPEGSurroundMode : std::uint8_t {
            None        = 0b000,
            Reserved1   = 0b001,
            Surround51  = 0b010,
            Surround71  = 0b011,
            Reserved4   = 0b100,
            Reserved5   = 0b101,
            Reserved6   = 0b110,
            Other       = 0b111
        };

        MPEGSurroundMode mpegSurroundMode = MPEGSurroundMode::None;
        std::uint8_t rfa = 0; // 2bit?
    };

    CoderField coderField;
    std::uint8_t rfa = 0; // !!!
    std::vector<std::uint8_t> codecSpecificConfig;
};
struct FACChannelParameters {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.11 FAC channel parameters data entity - type 10

    struct Layout {
        static constexpr LayoutHelper BaseEnhancement{19,1};
        static constexpr LayoutHelper RobustnessMode{17,2};
        static constexpr LayoutHelper RMFlag{16,1};
        static constexpr LayoutHelper SpectrumOccupancy{13,3};
        static constexpr LayoutHelper InterleaverDepth{12,1};
        static constexpr LayoutHelper MSCMode{10,2};
        static constexpr LayoutHelper SDCMode{9,1};
        static constexpr LayoutHelper NumberOfServices{5,4};
        static constexpr LayoutHelper RFA{1,4};
        static constexpr LayoutHelper RFU{0,1};
    };


    // not perfect
    // RMFlag = 0
    // 00 A
    // 01 B
    // 10 C
    // 11 D
    // RMFlag = 1
    // 00 E
    // may be check as (rmFlag, robustnessMode)
    enum class RobustnessMode : std::uint8_t {
        A = 0,
        B = 1,
        C = 2,
        D = 3,
        E = 4
    };

    bool enhancementLayer = false;
    RobustnessMode robustnessMode = RobustnessMode::A;
    bool rmFlag = false;

        enum class SpectrumOccupancy : std::uint8_t {
        SO0 = 0,
        SO1 = 1,
        SO2 = 2,
        SO3 = 3,
        SO4 = 4,
        SO5 = 5,
        SO6 = 6,
        SO7 = 7
    };

    SpectrumOccupancy spectrumOccupancy = SpectrumOccupancy::SO0;
    bool interleaverDepth = false;
    enum class MSCMode : std::uint8_t {
        Mode0 = 0,
        Mode1 = 1,
        Mode2 = 2,
        Mode3 = 3
    };

    MSCMode mscMode = MSCMode::Mode0;
    bool sdcMode = false;
    std::uint8_t numberOfServices = 0;
    std::uint8_t rfa = 0; // 4 bits
    bool rfu = false;
};

struct OtherServices {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.12 Alternative frequency signalling:
    // Other services data entity - type 11

    //TODO: review the Frequency part, this may be entirely wrong
    // but may be okay
    struct Layout {
        static constexpr LayoutHelper ShortIdAnnouncementFlag{31,1};
        static constexpr LayoutHelper ShortIdAnnouncementId{29,2};
        static constexpr LayoutHelper RegionScheduleFlag{28,1};
        static constexpr LayoutHelper SameService{27,1};
        static constexpr LayoutHelper RFA{25,2};
        static constexpr LayoutHelper SystemId{20,5};
    };

    static constexpr unsigned FixedLayoutBits = 12;


    bool announcementIdFlag = false;
    std::uint8_t shortIdOrAnnouncementId = 0;
    bool regionScheduleFlag = false;
    bool sameService = false;
    std::uint8_t rfa = 0;



    enum class SystemId : std::uint8_t {
        DRM             = 0b00000,
        AM_AMSS         = 0b00001,
        AM              = 0b00010,
        FM_RDS_EU       = 0b00011,
        FM_RDS_PI_EU    = 0b00100,
        FM_EU           = 0b00101,
        FM_RDS_ASIA     = 0b00110,
        FM_RDS_PI_ASIA  = 0b00111,
        FM_ASIA         = 0b01000,
        DAB_24          = 0b01001,
        DAB_16          = 0b01010,
        DAB_DATA_32     = 0b01011
    };

    SystemId systemId = SystemId::DRM;

    struct RegionSchedule {
        struct Layout {
            static constexpr LayoutHelper RegionId{4,4};
            static constexpr LayoutHelper ScheduleId{0,4};
        };

        std::uint8_t regionId = 0;
        std::uint8_t scheduleId = 0;
    };


    std::optional<RegionSchedule> regionSchedule;
    std::optional<std::uint32_t> otherServiceId; // variable size!!!!

    // regi struct frequency:
    // hat, ha a systemId az egesz entityre vonatkozik
    // akkor igazabol nem is frekvenciankent valtozik
    // aka: ez egy switch case az implementacioban talan
    // + a meret nem fix

    struct Frequency {
        // simpler version
        std::uint32_t value = 0;

    };

    std::vector<Frequency> frequencies;
};

struct LanguageAndCountry {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.13 Language and country data entity - type 12

    struct Layout {
        static constexpr LayoutHelper ShortId{42, 2};
        static constexpr LayoutHelper RFU{40, 2};
        static constexpr LayoutHelper LanguageCode{16, 24};
        static constexpr LayoutHelper CountryCode{0, 16};
    };

    static constexpr unsigned FixedLayoutBits = 44;
    
    std::uint8_t shortId = 0; // 2 bits
    std::uint8_t rfu     = 0; // 2bits, "shall be zero"

    // ISO 639-2
    // like: "hun", "eng"
    // Unspecified: "---"
    std::array<char, 3> languageCode{'-', '-', '-'};
    // ISO 3166
    // like: "hu", "gb"
    // Unspecified: "--"
    std::array<char, 2> countryCode{'-', '-'};
};

struct DetailedRegionDefinition {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.14 Alternative frequency signalling:
    // detailed region definition data entity - type 13

    struct Layout {
        //static constexpr LayoutHelper RegionId{48,4}; // uhm, {0,4} ?
        static constexpr LayoutHelper RegionId{0,4};
    };

    static constexpr unsigned FixedLayoutBits = 4;

    std::uint8_t regionId = 1;

    struct Square {
        struct Layout {
            static constexpr LayoutHelper RFU{47,1};
            static constexpr LayoutHelper Latitude{35,12};
            static constexpr LayoutHelper Longitude{22,13};
            static constexpr LayoutHelper LatitudeExtent{11,11};
            static constexpr LayoutHelper LongitudeExtent{0,11};
        };
        static constexpr unsigned FixedLayoutBits = 48;
        bool rfa = false;

        std::int16_t latitude         = 0;
        std::int16_t longitude        = 0;
        std::uint16_t latitudeExtent  = 0;
        std::uint16_t longitudeExtent = 0;
    };

    std::vector<Square> squares;

};

struct PacketStreamFECParameters {
    // ETSI ES 201 980 V4.3.1
    // 6.4.3.15 Packet stream FEC parameters data entity - type 14

    struct Layout {
        static constexpr LayoutHelper StreamId{26,2};
        static constexpr LayoutHelper RFU{24,2};
        static constexpr LayoutHelper R{16,8};
        static constexpr LayoutHelper C{8,8};
        static constexpr LayoutHelper PacketLength{0,8};
    };

    static constexpr unsigned FixedLayoutBits = 28;

    std::uint8_t streamId = 0; // 2 bits
    std::uint8_t rfu = 0; 
    std::uint8_t R = 1;
    std::uint8_t C = 1;
    std::uint8_t packetLength = 1;
};


// Dios mio....
// TODO!!
struct Extension {
    // ETSI ES 201 980 V4.3.1
    //6.4.3.16 Extension data entity - type 15
    

    //yeah... 

    enum class ExtensionType : std::uint8_t {
        ServiceLinkingInformation = 0
        // other values reserved for future extensions
    };


};

}
