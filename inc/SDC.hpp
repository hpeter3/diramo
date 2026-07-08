#pragma once

class SDC {
public:
    //AFS_index,    // 4 bits
    //data_field,   // n bytes
    //CRC,          //16 bits --> CRC16-CCIT
    //padding       //k bits

    // ES 201 980 6.4.2
    //TODO
    enum : {
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_0 = 37,
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_1 = 43,
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_2 = 85,
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_3 = 97,
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_4 = 184,
        RobustnessMode_A_SDCMode_0_Spectrum_Occupancy_5 = 207,
        RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_0 = 17,
        RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_1 = 20,
        RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_2 = 41,      RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_3 = 47,
        RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_4 = 91,
        RobustnessMode_A_SDCMode_1_Spectrum_Occupancy_5 = 102,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_0 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_1 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_2 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_3 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_4 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_5 = 37,
        RobustnessMode_B_SDCMode_1_Spectrum_Occupancy_0 = 37,
        RobustnessMode_B_SDCMode_1_Spectrum_Occupancy_1 = 37,
        RobustnessMode_B_SDCMode_1_Spectrum_Occupancy_2 = 37,
        RobustnessMode_B_SDCMode_1_Spectrum_Occupancy_3 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_4 = 37,
        RobustnessMode_B_SDCMode_0_Spectrum_Occupancy_5 = 37,

    }DataFieldLength;
};
