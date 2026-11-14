#pragma once
#include <string>

// One simulated banking transaction; amount is a double for this starter only.
// If monetary arithmetic is added, prefer integer cents to avoid rounding errors.
struct Transaction {
    int transactionId;
    std::string accountNumber;
    std::string type;
    double amount;
    std::string date;  // YYYY-MM-DD, for easy lexicographic ordering.
    double balance;
};
