#pragma once

#include "CustomerRegistry.h"
#include "Transaction.h"

#include <string>
#include <vector>

// Paths to our three separate banking data files.
struct BankingStoragePaths {
    std::string accountsCsv;
    std::string activityCsv;
    std::string generatedCsv;
};

class BankingOperationService {
private:
    CustomerRegistry& registry;

    [[maybe_unused]] const std::vector<Transaction>& originalTransactions;


    BankingStoragePaths paths;

public:
    BankingOperationService(
        CustomerRegistry& customerRegistry,
        const std::vector<Transaction>& transactions,
        const BankingStoragePaths& storagePaths
    );

    // Deposit money into checking or savings.
    bool deposit(
        int customerId,
        const std::string& accountType,
        long long amountCents
    );

    // Withdraw money from checking or savings.
    bool withdraw(
        int customerId,
        const std::string& accountType,
        long long amountCents
    );

    // Transfer between a customer's checking
    // and savings accounts.
    bool transfer(
        int customerId,
        const std::string& fromAccount,
        const std::string& toAccount,
        long long amountCents
    );
};
