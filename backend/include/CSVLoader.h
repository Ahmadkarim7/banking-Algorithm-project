
#pragma once

#include <string>
#include <vector>
#include "Transaction.h"

// Load banking transactions from a CSV file
std::vector<Transaction> loadTransactions(
    const std::string& filename
);
