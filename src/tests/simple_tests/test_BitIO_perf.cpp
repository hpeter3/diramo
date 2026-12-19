/*
 * test_BitIO_perf.cpp
 * Author: Peter Adam Homolya
 * Purpose: testing the performance of BitIO::writeBits implementations
 * SPDX-License-Identifier: GPL-3.0-or-later
*/


#include "../../util/BitIO.hpp"
#include <chrono>
#include <iostream>

// g++ -std=c++20 -O3 -DNDEBUG -o bench test_BitIO_perf.cpp ../../util/BitIO.cpp
// time ./bench

// uncomment the old writeBits or the new one to compare performance
// TODO: automatic test between the two versions

int main() {
    constexpr int N = 10000000;

    BitIO b;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < N; ++i) {
        b.clear();

        b.writeBits(0x123456, 24);
        b.writeBits(0x55, 7);
        b.writeBits(0x123, 11);
        b.writeBits(0x3fff, 14);
    }

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << std::chrono::duration<double>(end - start).count() << std::endl;
}
