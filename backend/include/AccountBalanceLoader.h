#pragma once

#include "CustomerAccount.h"
#include <string>
#include <vector>

// Restore balances for customers already in the registry.
// Returns false if the saved file is invalid.
bool loadAccountBalances(
    std::vector<CustomerAccount>& customers,
    const std::string& filename
);
