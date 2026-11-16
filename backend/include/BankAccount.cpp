
#include "BankAccount.h"
#include <limits>
#include <stdexcept>

// Constructor
BankAccount::BankAccount(
    const std::string& accountNumber,
    long long startingBalanceCents)
    : accountNumber(accountNumber),
      balanceCents(startingBalanceCents)
{
    if (accountNumber.empty() || startingBalanceCents < 0) {
        throw std::invalid_argument("Invalid account information");
    }
}

// Return account number
std::string BankAccount::getAccountNumber() const {
    return accountNumber;
}

// Return balance in cents
long long BankAccount::getBalance() const {
    return balanceCents;
}

// Deposit money
bool BankAccount::deposit(long long amountCents) {
    if (amountCents <= 0) {
        return false;
    }

    if (amountCents >
        std::numeric_limits<long long>::max() - balanceCents) {
        return false;
    }

    balanceCents += amountCents;
    return true;
}

// Withdraw money
bool BankAccount::withdraw(long long amountCents) {
    if (amountCents <= 0 || amountCents > balanceCents) {
        return false;
    }

    balanceCents -= amountCents;
    return true;
}

// Transfer money to another account
bool BankAccount::transferTo(BankAccount& other,
                             long long amountCents) {
    if (this == &other || amountCents <= 0 ||
        amountCents > balanceCents) {
        return false;
    }

    if (amountCents >
        std::numeric_limits<long long>::max() - other.balanceCents) {
        return false;
    }

    balanceCents -= amountCents;
    other.balanceCents += amountCents;

    return true;
}
