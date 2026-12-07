#pragma once

#include "Transaction.h"
#include <algorithm>
#include <vector>

// Prepare a vector sorted by customer ID.
// Preparation: O(n log n).
inline std::vector<Transaction> sortByCustomerId(
    const std::vector<Transaction>& transactions
) {
    std::vector<Transaction> sorted = transactions;

    std::sort(
        sorted.begin(),
        sorted.end(),
        [](const Transaction& a, const Transaction& b) {
            return a.customerId < b.customerId;
        }
    );

    return sorted;
}

// Binary Search for a customer ID.
// Requires a vector already sorted by customer ID.
// Search: O(log n) worst-case.
inline const Transaction* binarySearchCustomer(
    const std::vector<Transaction>& sorted,
    int customerId
) {
    auto it = std::lower_bound(
        sorted.begin(),
        sorted.end(),
        customerId,
        [](const Transaction& transaction, int id) {
            return transaction.customerId < id;
        }
    );

    if (it == sorted.end() || it->customerId != customerId) {
        return nullptr;
    }

    return &(*it);
}
