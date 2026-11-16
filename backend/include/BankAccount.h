
#pragma once
#include <string>

class BankAccount {
private:
    std::string accountNumber;
    long long balanceCents;

public:
    // Constructor
    BankAccount(const std::string& accountNumber,
                long long startingBalanceCents);

    // Getters
    std::string getAccountNumber() const;
    long long getBalance() const;

    // Banking operations
    bool deposit(long long amountCents);
    bool withdraw(long long amountCents);
    bool transferTo(BankAccount& other, long long amountCents);
};
