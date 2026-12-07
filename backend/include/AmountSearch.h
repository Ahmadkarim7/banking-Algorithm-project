#pragma once

#include "Transaction.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

// Convert transaction amounts to integer cents.
inline long long transactionAmountCents(
    const Transaction& transaction
) {
    return std::llround(transaction.amount * 100.0);
}

// Create a sorted copy of the transactions.
// Preparation time: O(n log n).
inline std::vector<Transaction> prepareAmountSearchVector(
    const std::vector<Transaction>& transactions
) {
    std::vector<Transaction> sorted = transactions;

    std::sort(
        sorted.begin(),
        sorted.end(),
        [](const Transaction& a, const Transaction& b) {
            return transactionAmountCents(a) <
                   transactionAmountCents(b);
        }
    );

    return sorted;
}

// Count transactions by amount using binary-search boundaries.
// Requires transactions already sorted by amount.
// Counting time: O(log n).
inline std::size_t countVectorByAmount(
    const std::vector<Transaction>& sorted,
    long long thresholdCents,
    bool greaterThan
) {
    auto first = std::lower_bound(
        sorted.begin(),
        sorted.end(),
        thresholdCents,
        [](const Transaction& transaction, long long amount) {
            return transactionAmountCents(transaction) < amount;
        }
    );

    auto afterLast = std::upper_bound(
        sorted.begin(),
        sorted.end(),
        thresholdCents,
        [](long long amount, const Transaction& transaction) {
            return amount < transactionAmountCents(transaction);
        }
    );

    if (greaterThan) {
        return static_cast<std::size_t>(
            sorted.end() - afterLast
        );
    }

    return static_cast<std::size_t>(
        afterLast - first
    );
}
