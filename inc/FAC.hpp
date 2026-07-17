/*
 * FAC.hpp
 * Author: Ádám Kiss PhD
 * Purpose: Representation of FAC (ETSI ES 201 980 V4.3.1)
 * SPDX-License-Identifier: <TODO>
 * All rights reserved. 2026
 */
#pragma once
#include<cstdint>

namespace diramo{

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
