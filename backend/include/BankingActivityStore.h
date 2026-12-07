#pragma once

#include <string>

struct BankingActivityRecord {
    int transactionId;
    int customerId;
    std::string accountNumber;
    std::string action;
    long long amountCents;
    long long balanceAfterCents;
    int relatedTransactionId = 0;
};

bool appendBankingActivity(
    const BankingActivityRecord& record,
    const std::string& filename
);
