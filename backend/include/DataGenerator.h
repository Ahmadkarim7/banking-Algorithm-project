
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "Transaction.h"

// Generate repeatable synthetic transactions
// using a fixed random seed.
std::vector<Transaction> generateTransactions(
    std::size_t count,
    std::uint32_t seed
);