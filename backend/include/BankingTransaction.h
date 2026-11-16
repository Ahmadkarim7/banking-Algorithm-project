#pragma once
#include <string>

struct BankingTransaction {
    int transactionId;
    std::string accountNumber;
    std::string type;
    long long amountCents;
    std::string date;
    long long balanceAfterCents;
};