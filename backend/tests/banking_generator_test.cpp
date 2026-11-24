
#include "DataGenerator.h"

#include <cassert>
#include <iostream>

int main() {
    // Generate the same dataset twice
    auto data1 = generateBankingTransactions(1000, 42);
    auto data2 = generateBankingTransactions(1000, 42);

    assert(data1.size() == 1000);
    assert(data2.size() == 1000);

    // Starting balances in cents
    long long checkingBalance = 500000;
    long long savingsBalance = 800000;

    for (std::size_t i = 0; i < data1.size(); ++i) {
        const BankingTransaction& t = data1[i];
        const BankingTransaction& copy = data2[i];

        // Verify unique sequential IDs
        assert(t.transactionId == static_cast<int>(i + 1));

        // Verify reproducibility
        assert(t.accountNumber == copy.accountNumber);
        assert(t.type == copy.type);
        assert(t.amountCents == copy.amountCents);
        assert(t.date == copy.date);
        assert(t.balanceAfterCents == copy.balanceAfterCents);

        assert(t.amountCents > 0);

        // Select the correct account balance
        long long* balance = nullptr;

        if (t.accountNumber == "ACC001") {
            balance = &checkingBalance;
        } else {
            assert(t.accountNumber == "ACC002");
            balance = &savingsBalance;
        }

        // Reconstruct the account balance
        if (t.type == "Deposit" || t.type == "Transfer In") {
            *balance += t.amountCents;
        } else {
            assert(t.type == "Withdrawal" ||
                   t.type == "Transfer Out");

            assert(*balance >= t.amountCents);
            *balance -= t.amountCents;
        }

        // Verify the recorded balance
        assert(*balance == t.balanceAfterCents);

        // Every transfer out must have a matching transfer in
        if (t.type == "Transfer Out") {
            assert(i + 1 < data1.size());

            const BankingTransaction& next = data1[i + 1];

            assert(next.type == "Transfer In");
            assert(next.accountNumber != t.accountNumber);
            assert(next.amountCents == t.amountCents);
            assert(next.date == t.date);
        }
    }

    std::cout << "Dataset size test passed\n";
    std::cout << "Unique ID test passed\n";
    std::cout << "Reproducibility test passed\n";
    std::cout << "Running balance test passed\n";
    std::cout << "Transfer consistency test passed\n";

    std::cout << "\nAll banking generator tests passed!\n";

    return 0;
}