#pragma once
//#include <ctime>
#include <chrono>
//precise time
//void


/*
 *
 * time at DRMTime
 * time at transmitter
 * DRM Timestamps (ETSI TS 102 820 Annex B)
 * 400 ms "ticks"
 * should be placed in a namespace {}
 *
 */
using PreciseTime = std::chrono::system_clock::time_point;

class CDRMTime {
public:
    CDRMTime() = default;
    //std::timespec ts;
    // utc0
    // GPS (optional??)
    // UTC
    //std::chrono::utc_clock
    // auto now = std::chrono::system_clock::now();
    // DRM = UTC + UTC0
    PreciseTime GetPreciseTime() const;
    std::uint64_t CurrentUTCusec() const;
    std::uint64_t CurrentDRMusec() const; // 400 ms

    //tist stuff
    std::uint64_t tist_sec() const;
    std::uint16_t tist_msec() const;

    void DateTime() const; // mjd julian calender + hour + min, TODO!

    static void Wait(std::chrono::microseconds dur);

    void Increment();
    void CheckLeapSec(); // TODO later
private:
    std::uint16_t utco{0};
    std::time_t drmT0{0};
    //std::uint64_t muxDRMusec{0};
    std::uint64_t tistDelayusec{0};
    std::uint64_t tistMin{0};
    std::uint32_t tistFrame{0};
};
