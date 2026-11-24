#pragma once

#include <cstddef>
#include <vector>
#include "Transaction.h"

// Results from scanning the transaction dataset.
struct FraudScanResult {
    std::size_t transactionsScanned = 0;
    std::size_t suspiciousCount = 0;
    std::size_t confirmedFraudCount = 0;

    // Accuracy measurements
    std::size_t truePositives = 0;
    std::size_t falsePositives = 0;
    std::size_t trueNegatives = 0;
    std::size_t falseNegatives = 0;
};

// Scan the entire dataset for potentially suspicious transactions.
FraudScanResult scanTransactions(
    const std::vector<Transaction>& transactions
);