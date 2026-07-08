#include "DRMTime.h"
#include <chrono>
#include <cstdint>
#include <thread>
#include <ctime>
//using namespace std::chrono;

PreciseTime CDRMTime::GetPreciseTime() const {
    // maybe this is wrong since we might actually need to adjust to UTC epoch
    // and steady_clock has no "UTC epoch"
    //return std::chrono::steady_clock::now();

    //system_clock has epoch
    //https://en.cppreference.com/cpp/chrono/system_clock
    return std::chrono::system_clock::now();

}

std::uint64_t CDRMTime::CurrentUTCusec() const {
    //https://en.cppreference.com/cpp/chrono/time_point/time_since_epoch
    // cast might be needed since it's unclear if it gives back nano secs or smt else
    return std::chrono::duration_cast<std::chrono::microseconds>(GetPreciseTime().time_since_epoch()).count();
}

//from wscs (from tv_nsec format)
std::uint64_t CDRMTime::CurrentDRMusec() const {
    return CurrentUTCusec()- static_cast<std::uint64_t>(utco) * 1000000ULL; // 1'000'000

}

// shouldn't be a constant 400ms for the frame
// we should ALWAYS calculate the duration manually
// to get approx 400 ms instead of things like 450ms because of  sleep_for implementation stuff
void CDRMTime::Wait(std::chrono::microseconds duration) {

    //Alternative needed
    //since this is AT LEAST duration
    // one with a better distribution function
    // std::this_thread::sleep_for(duration);
}

//
CDRMTime::WaitForTick() {


}

/*
 * Increment --> 150 tistFrames == 1 min
 * tistMin++
 * muxDrmusec ++400000ULL
 */
void CDRMTime::Increment() {

}
