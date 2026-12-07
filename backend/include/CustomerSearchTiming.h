#pragma once

#include "CustomerSearch.h"
#include "DoublyLinkedList.h"

#include <atomic>
#include <chrono>
#include <vector>

struct CustomerSearchResult {
    bool found;
    bool resultsMatch;
    double linearTimeUs;
    double binaryTimeUs;
};

inline CustomerSearchResult measureCustomerSearch(
    const DoublyLinkedList& list,
    const std::vector<Transaction>& sorted,
    int customerId
) {
    using Clock = std::chrono::steady_clock;
    constexpr int trials = 100;

    volatile int searchId = customerId;

    const Transaction* linearResult = nullptr;
    const Transaction* binaryResult = nullptr;

    // Measure linked-list linear search
    auto start = Clock::now();

    for (int i = 0; i < trials; i++) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        linearResult = list.findByCustomerId(searchId);
    }

    auto end = Clock::now();

    double linearUs =
        std::chrono::duration<double, std::micro>(
            end - start
        ).count() / trials;

    // Measure vector binary search
    start = Clock::now();

    for (int i = 0; i < trials; i++) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        binaryResult = binarySearchCustomer(sorted, searchId);
    }

    end = Clock::now();

    double binaryUs =
        std::chrono::duration<double, std::micro>(
            end - start
        ).count() / trials;

    bool foundLinear = linearResult != nullptr;
    bool foundBinary = binaryResult != nullptr;

    return {
        foundLinear,
        foundLinear == foundBinary,
        linearUs,
        binaryUs
    };
}
