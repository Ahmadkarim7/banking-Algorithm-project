#pragma once

#include "AmountSearch.h"
#include "DoublyLinkedList.h"

#include <chrono>
#include <cstddef>
#include <vector>

struct AmountSearchTimingResult {
    std::size_t linearMatches;
    std::size_t vectorMatches;
    bool resultsMatch;
    double linearTimeUs;
    double vectorTimeUs;
};

inline AmountSearchTimingResult measureAmountSearch(
    const DoublyLinkedList& linkedList,
    const std::vector<Transaction>& sortedVector,
    long long thresholdCents,
    bool greaterThan
) {
    using Clock = std::chrono::steady_clock;
    constexpr int trials = 100;

    // Volatile values prevent the compiler from
    // eliminating repeated searches as unused work.
    volatile long long threshold = thresholdCents;
    volatile std::size_t linearTotal = 0;
    volatile std::size_t vectorTotal = 0;

    // Measure linked-list linear search.
    auto start = Clock::now();

    for (int i = 0; i < trials; ++i) {
        linearTotal += linkedList.countByAmount(
            threshold, greaterThan
        );
    }

    auto end = Clock::now();

    double linearUs =
        std::chrono::duration<double, std::micro>(
            end - start
        ).count() / trials;

    // Measure binary range search on sorted vector.
    start = Clock::now();

    for (int i = 0; i < trials; ++i) {
        vectorTotal += countVectorByAmount(
            sortedVector, threshold, greaterThan
        );
    }

    end = Clock::now();

    double vectorUs =
        std::chrono::duration<double, std::micro>(
            end - start
        ).count() / trials;

    std::size_t linearCount = linearTotal / trials;
    std::size_t vectorCount = vectorTotal / trials;

    return {
        linearCount,
        vectorCount,
        linearCount == vectorCount,
        linearUs,
        vectorUs
    };
}
