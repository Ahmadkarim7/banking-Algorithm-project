#pragma once

#include "Transaction.h"
#include <string>

// Append a simulated banking transaction to the
// separate, searchable generated transaction CSV.
bool appendGeneratedTransaction(
    const Transaction& transaction,
    const std::string& filename
);
