/*
 * FAC.hpp
 * Authors: Ádám Kiss PhD, Peter Adam Homolya
 * Purpose: Representation of FAC (ETSI ES 201 980 V4.3.1)
 * SPDX-License-Identifier: GPL-3.0-or-later
 * All rights reserved. 2026
 */

#pragma once
#include<cstdint>
#include <vector>


/*
 * changed FAC.hpp to resemble SDC.hpp (enum classes, structs)
 * the old one will be commented out for now
 * still needs an FACImplementation.cpp, TODO!
*/

namespace diramo {

struct FAC {
    
    static constexpr unsigned ChannelParameterBits = 20;
    static constexpr unsigned ServiceParameterBits = 44; // 88 bits if it's mode E
    static constexpr unsigned CRCBits = 8;  

    enum class RobustnessMode : std::uint8_t {
        A,
        B,
        C,
        D,
        E
    };

    struct Channel {
        enum class Layer : bool {
            Base        = false,
            Enhancement = true
        };

        enum class Identity : std::uint8_t {
            FirstValid   = 0,
            Intermediate = 1,
            Last         = 2,
            FirstInvalid = 3
        };
        // another idea
        // if ModeA-D --> RMFlag = false
        // if ModeE --> RMFlag = true
        // diff. logic
        enum class RMFlag : bool {
            ModeABCD = false,
            ModeE    = true
        };


        // basically:
        // the value 0 here depends on the RMFlag:
        // ModeABCD -> SO_4_5_kHz
        // ModeE -> SO_100_kHz
        enum class SpectrumOccupancy : std::uint8_t {
            SO_4_5_kHz = 0,
            SO_5_kHz   = 1,
            SO_9_kHz   = 2,
            SO_10_kHz  = 3,
            SO_18_kHz  = 4,
            SO_20_kHz  = 5,
            SO_100_kHz = 0 // mode E only
        };

        enum class InterLeaver : bool {
            Long = false, // 2s for mode A-D, 600ms for mode E
            Short = true // 400ms for mode A-D, reserved value for mode E
        };

        // 2 bit field!
        enum class MSCMode : std::uint8_t {
            Mode00 = 0b00, // QAM64 or QAM16
            Mode11 = 0b11 // QAM16 or QAM4
        };

        enum class SDCMode : bool {
            Mode0 = false,
            Mode1 = true
        };

        enum class ServiceConfiguration : std::uint8_t {
            Audio4      = 0,
            Data1       = 1,
            Data2       = 2,
            Data3       = 3,
            Audio1      = 4,
            Audio1Data1 = 5,
            Audio1Data2 = 6,
            Audio1Data3 = 7,
            Audio2      = 8,
            Audio2Data1 = 9,
            Audio2Data2 = 10,
            Reserved11  = 11,
            Audio3      = 12,
            Audio3Data1 = 13,
            Reserved14  = 14,
            Data4       = 15
        };

        Layer layer = Layer::Base;
        Identity identity = Identity::FirstValid;

        // these two shall be the same btw
        RMFlag rmFlag = RMFlag::ModeABCD;
        RobustnessMode robustnessMode = RobustnessMode::A;

        SpectrumOccupancy spectrumOccupancy = SpectrumOccupancy::SO_10_kHz;
        InterLeaver interLeaver = InterLeaver::Long;
        MSCMode mscMode = MSCMode::Mode00;
        SDCMode sdcMode = SDCMode::Mode0;
        ServiceConfiguration serviceConfiguration = ServiceConfiguration::Audio1;
        std::uint8_t reconfIndex = 0; // 3 bits
        bool toggleFlag = false; // 1 bit
        bool rfu = false; // 1 bit

    };
    
    struct Service {

        enum class Language : std::uint8_t {
            None = 0,
            Arabic = 1,
            Bengali = 2,
            ChineseMandarin = 3,
            Dutch = 4,
            English = 5,
            French = 6,
            German = 7,
            Hindi = 8,
            Japanese = 9,
            Javanese = 10,
            Korean = 11,
            Portuguese = 12,
            Russian = 13,
            Spanish = 14,
            Other = 15
        };

        enum class ProgrammeType : std::uint8_t {
            None = 0,
            News = 1,
            CurrentAffairs = 2,
            Information = 3,
            Sport = 4,
            Education = 5,
            Drama = 6,
            Culture = 7,
            Science = 8,
            Varied = 9,
            PopMusic = 10,
            RockMusic = 11,
            EasyListeningMusic = 12,
            LightClassical = 13,
            SeriousClassical = 14,
            OtherMusic = 15,
            WeatherMeteorology = 16,
            FinanceBusiness = 17,
            ChildrensProgrammes = 18,
            SocialAffairs = 19,
            Religion = 20,
            PhoneIn = 21,
            Travel = 22,
            Leisure = 23,
            JazzMusic = 24,
            CountryMusic = 25,
            NationalMusic = 26,
            OldiesMusic = 27,
            FolkMusic = 28,
            Documentary = 29,
            AlarmIndicator = 30,
            SkipIndicator = 31
        };

        std::uint32_t serviceIdentifier = 0; // 24 bits
        std::uint8_t shortId = 0; // 2 bits
        bool audioCA = false; // 1 bit
        Language language = Language::None;
        bool dataService = false;

        // Audio service: ProgrammeType
        // Data service: Application Identifier
        // special values, regardless of Audio/data flags
        // 30: Warning/Alarm indicator
        // 31: Skip multiplex indicator 
        std::uint8_t serviceDescriptor = 0; // 5 bits 
        bool dataCA = false; // 1 bit
        std::uint8_t rfa = 0; // 6 bits

    };

    Channel channel;
    std::vector<Service> services; // one service for RM=A-d, 2 for RM=E

    std::uint8_t crc = 0; // 8 bits, CRC8.cpp
};
}
/*

// Note: No DRM Mode E in this implementation
namespace fac{
	//TODO rename channel descriptor
struct fac_descriptor{
    enum : bool {
        Base = false,
        Enhancement = true
    } enhancement_flag;

    bool RM_flag; //must be 0 for DRM Mode ABCD
    enum : std::uint8_t{
        bw_4_5_kHz = 0,
        bw_5_kHz = 1,
        bw_9_kHz = 2,
        bw_10_kHz = 3,
        bw_18_kHz = 4,
        bw_20_kHz = 5,
        //bw_100_kHz = 0, //for DRM Mode E; do not use until full implementation
    } spectrum_occupancy; //3bit
    enum : bool {
        interleave_2s = 0,
        interleave_400ms = 1,
        //interleave_600ms = 1 //for DRM Mode E; do not use until full implementation
    } depth_flag;
    enum : std::uint8_t{
        QAM64 = 0b00,
        QAM16 = 0b11,
        //DRM Mode E options are not implmented
    } MSC_mode;
    enum : bool {
        QAM16_CR0_5 = 0,
        QAM4_CR0_5 = 1,
        //DRM Mode E options are not implmented
    } SDC_Mode;
    enum {
        N_4_audio_0_data = 0,
        N_0_audio_1_data = 1,
        N_0_audio_2_data = 2,
        N_0_audio_3_data = 3,
        N_1_audio_0_data = 4,
        N_1_audio_1_data = 5,
        N_1_audio_2_data = 6,
        N_1_audio_3_data = 7,
        N_2_audio_0_data = 8,
        N_2_audio_1_data = 9,
        N_2_audio_2_data = 10,
        // = 11,
        N_3_audio_0_data = 12,
        N_3_audio_1_data = 13,
        // = 14,
        N_0_audio_4_data = 15,
    }number_of_services; //4bit
    
    std::uint8_t reconf_index; //3 bits
    bool toogle_flag; //must be 0 for DRM Mode ABCD

};

struct service_parameter {
    std::uint32_t service_identifier; //24 bit!! See Annex T of ETSI ES 201 980 V4.2.1 (2021-01)
    
    std::uint8_t short_id; //the same ID used in the SDC;  The     Short Id is assigned for the duration of the service and is maintained through multiplex reconfigurations 
    
    enum {
        NOT_AUDIO = 0,
        FREE = 0,
        CONDITIONAL_ACCESS = 1
    } AudioCAIndication;
    
    enum {
        AUDIO = 0,
        DATA = 1,
    } audio_data_type;
    
    union{
        enum : std::uint8_t {
            Warning_Alarm = 30, //Annex N of ETSI ES 201 980 V4.2.1 (2021-01); and 6.3.4
            Ask_Receiver_To_skip = 31,
        } data_stream;
        enum ProgrammeType : std::uint8_t {
            None = 0,
            News = 1,
            CurrentAffairs = 2,
            Information = 3,
            Sport = 4,
            Education = 5,
            Drama = 6,
            Culture = 7,
            Science = 8,
            Varied = 9,
            PopMusic = 10,
            RockMusic = 11,
            EasyListeningMusic = 12,
            LightClassical = 13,
            SeriousClassical = 14,
            OtherMusic = 15,
            WeatherMeteorology = 16,
            FinanceBusiness = 17,
            ChildrensProgrammes = 18,
            SocialAffairs = 19,
            Religion = 20,
            PhoneIn = 21,
            Travel = 22,
            Leisure = 23,
            JazzMusic = 24,
            CountryMusic = 25,
            NationalMusic = 26,
            OldiesMusic = 27,
            FolkMusic = 28,
            Documentary = 29,
            AlarmIndicator = 30,
            SkipIndicator = 31,
        } audio_stream;;
    } service_descriptor; //5 bits

    enum {
        NOT_DATA = 0,
        FREE = 0,
        CONDITIONAL_ACCESS = 1
    } DataCAIndication;
    
    enum : std::uint8_t {
        None = 0,
        Arabic = 1,
        Bengali = 2,
        ChineseMandarin = 3,
        Dutch = 4,
        English = 5,
        French = 6,
        German = 7,
        Hindi = 8,
        Japanese = 9,
        Javanese = 10,
        Korean = 11,
        Portuguese = 12,
        Russian = 13,
        Spanish = 14,
        Other = 15,
    } Language;
};

namespace  FAC_block{
    namespace field_offsets {
	    const static size_t MSC_mode = 32;
    };

    struct FAC_MDI_block{
    	uint64_t channel_and_service_parameter;
	uint64_t crc;


	//TODO cast to byte array or memcpy like function for MDI integration
    }

    const static FAC_MDI_block getFACblock (fac_descrptor f, service_parameter s){
	    uint64_t ret = 0;

            set_field(ret, field_offsets::MSC_mode, f.MSC_mode);
	    //TODO others    

	    return ret;
    }
}
}
}
*/
