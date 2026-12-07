#include "BankingOperationService.h"

#include <limits>

BankingOperationService::BankingOperationService(
    CustomerRegistry& customerRegistry,
    const std::vector<Transaction>& transactions,
    const BankingStoragePaths& storagePaths
)
    : registry(customerRegistry),
      originalTransactions(transactions),
      paths(storagePaths)
{
}

bool BankingOperationService::deposit(
    int customerId,
    const std::string& accountType,
    long long amountCents
) {
    if (customerId <= 0 || amountCents <= 0) {
        return false;
    }

    if (accountType != "checking" &&
        accountType != "savings") {
        return false;
    }

    CustomerAccount* customer =
        registry.findCustomer(customerId);

    if (customer == nullptr) {
        return false;
    }

    BankAccount* account =
        (accountType == "checking")
            ? &customer->checking
            : &customer->savings;

    if (account->getBalance() < 0 ||
        amountCents >
            std::numeric_limits<long long>::max()
            - account->getBalance()) {
        return false;
    }

    return account->deposit(amountCents);
}

// Withdraw and transfer will be implemented later.


// Withdraw from an existing customer's account.
bool BankingOperationService::withdraw(
    int customerId,
    const std::string& accountType,
    long long amountCents
) {
    // Reject invalid customer IDs and amounts.
    if (customerId <= 0 || amountCents <= 0) {
        return false;
    }

    // Only checking and savings are supported.
    if (accountType != "checking" &&
        accountType != "savings") {
        return false;
    }

    // Find the customer.
    CustomerAccount* customer =
        registry.findCustomer(customerId);

    if (customer == nullptr) {
        return false;
    }

    // Select the correct account.
    BankAccount* account =
        (accountType == "checking")
            ? &customer->checking
            : &customer->savings;

    // Prevent withdrawals exceeding the balance.
    if (account->getBalance() < amountCents) {
        return false;
    }

    // Update the account in memory.
    return account->withdraw(amountCents);
}


// Transfer between a customer's checking and savings.
bool BankingOperationService::transfer(
    int customerId,
    const std::string& fromAccount,
    const std::string& toAccount,
    long long amountCents
) {
    // Validate the customer and amount.
    if (customerId <= 0 || amountCents <= 0) {
        return false;
    }

    // Only checking and savings are supported.
    if ((fromAccount != "checking" &&
         fromAccount != "savings") ||
        (toAccount != "checking" &&
         toAccount != "savings")) {
        return false;
    }

    // Cannot transfer to the same account.
    if (fromAccount == toAccount) {
        return false;
    }

    CustomerAccount* customer =
        registry.findCustomer(customerId);

    if (customer == nullptr) {
        return false;
    }

    BankAccount* source =
        (fromAccount == "checking")
            ? &customer->checking
            : &customer->savings;

    BankAccount* destination =
        (toAccount == "checking")
            ? &customer->checking
            : &customer->savings;

    // Protect against insufficient funds.
    if (source->getBalance() < amountCents) {
        return false;
    }

    // Protect against negative or overflowing balances.
    if (destination->getBalance() < 0 ||
        amountCents >
            std::numeric_limits<long long>::max()
            - destination->getBalance()) {
        return false;
    }

    // Complete the in-memory transfer.
    return source->transferTo(*destination, amountCents);
}
