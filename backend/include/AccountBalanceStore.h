#pragma once

#include "CustomerAccount.h"
#include <string>
#include <vector>

// Save the complete customer account snapshot.
bool saveAccountBalances(
    const std::vector<CustomerAccount>& customers,
    const std::string& filename
);
