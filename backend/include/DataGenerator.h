
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include "BankingTransaction.h"
#include "Transaction.h"

// Generate repeatable synthetic transactions
// using a fixed random seed.
std::vector<Transaction> generateTransactions(
    std::size_t count,
    std::uint32_t seed
);
 // Generate repeatable simulated banking transactions
// with account numbers, transaction types, and balances.
std::vector<BankingTransaction> generateBankingTransactions(
    std::size_t count,
    std::uint32_t seed
);
