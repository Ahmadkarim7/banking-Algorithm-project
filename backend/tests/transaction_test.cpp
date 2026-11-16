
#include "BankingTransaction.h"
#include <iostream>
#include <vector>

int main() {
    std::vector<BankingTransaction> transactions = {
        {1, "ACC001", "Deposit", 10000, "2026-11-16", 60000},
        {2, "ACC001", "Withdrawal", 3000, "2026-11-16", 57000},
        {3, "ACC001", "Transfer Out", 20000, "2026-11-16", 37000}
    };

    for (const auto& t : transactions) {
        std::cout << "Transaction ID: " << t.transactionId << "\n";
        std::cout << "Account: " << t.accountNumber << "\n";
        std::cout << "Type: " << t.type << "\n";
        std::cout << "Amount: $" << t.amountCents / 100.0 << "\n";
        std::cout << "Date: " << t.date << "\n";
        std::cout << "Balance After: $"
                  << t.balanceAfterCents / 100.0 << "\n";
        std::cout << "----------------------\n";
    }

    return 0;
}
