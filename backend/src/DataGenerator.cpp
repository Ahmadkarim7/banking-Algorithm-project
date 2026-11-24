
#include "DataGenerator.h"
#include "BankAccount.h"
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

// Format dates using two digits for month and day
std::string twoDigits(int value) {
    if (value < 10) {
        return "0" + std::to_string(value);
    }

    return std::to_string(value);
}

std::vector<Transaction> generateTransactions(
    std::size_t count,
    std::uint32_t seed
) {
    if (count > static_cast<std::size_t>(
        std::numeric_limits<int>::max())) {
        throw std::invalid_argument("Too many transactions");
    }

    std::vector<Transaction> transactions;
    transactions.reserve(count);

    // Fixed seed makes generated data repeatable
    std::mt19937 rng(seed);

    // Generate randomized transaction fields
    std::uniform_int_distribution<int> customerDist(30001, 40000);
    std::uniform_int_distribution<int> amountDist(100, 99999);
    std::uniform_int_distribution<int> monthDist(1, 12);
    std::uniform_int_distribution<int> dayDist(1, 28);
    std::uniform_int_distribution<int> categoryDist(0, 4);
    std::bernoulli_distribution fraudDist(0.03);

    const std::string categories[] = {
        "groceries",
        "electronics",
        "travel",
        "gaming",
        "fashion"
    };

    // Generate N transactions
    for (std::size_t i = 0; i < count; i++) {
        Transaction t{};

        // Unique transaction ID
        t.transactionId = static_cast<int>(i + 1);

        // Simulated customer ID
        t.customerId = customerDist(rng);

        // Simulated transaction amount
        t.amount = amountDist(rng) / 100.0;

        // Simulated date
        t.year = 2026;
        t.month = monthDist(rng);

        int day = dayDist(rng);

        t.transactionTimestamp =
            std::to_string(t.year) + "-" +
            twoDigits(t.month) + "-" +
            twoDigits(day) + "T12:00:00";

        // Merchant category
        t.merchantCategory = categories[categoryDist(rng)];

        // Synthetic fraud label
        t.isFraud = fraudDist(rng);

        transactions.push_back(t);
    }

    return transactions;
}

std::vector<BankingTransaction> generateBankingTransactions(
    std::size_t count,
    std::uint32_t seed
) {
    if (count > static_cast<std::size_t>(
        std::numeric_limits<int>::max())) {
        throw std::invalid_argument("Too many transactions");
    }

    // Two simulated accounts with starting balances in cents
    BankAccount checking("ACC001", 500000);
    BankAccount savings("ACC002", 800000);

    std::mt19937 rng(seed);

    std::uniform_int_distribution<int> accountDist(0, 1);
    std::uniform_int_distribution<int> actionDist(0, 2);
    std::uniform_int_distribution<int> amountDist(100, 20000);

    std::vector<BankingTransaction> records;
    records.reserve(count);

    while (records.size() < count) {
        BankAccount& source =
            accountDist(rng) == 0 ? checking : savings;

        BankAccount& destination =
            (&source == &checking) ? savings : checking;

        long long amountCents = amountDist(rng);
        int action = actionDist(rng);

        std::string date = "2026-11-" +
            twoDigits(static_cast<int>(records.size() % 28) + 1);

        // Transfer: record both the money leaving and arriving
        if (action == 2 &&
            records.size() + 1 < count &&
            source.transferTo(destination, amountCents)) {

            records.push_back({
                static_cast<int>(records.size() + 1),
                source.getAccountNumber(),
                "Transfer Out",
                amountCents,
                date,
                source.getBalance()
            });

            records.push_back({
                static_cast<int>(records.size() + 1),
                destination.getAccountNumber(),
                "Transfer In",
                amountCents,
                date,
                destination.getBalance()
            });
        }
        // Withdrawal: only succeeds with sufficient funds
        else if (action == 1 && source.withdraw(amountCents)) {
            records.push_back({
                static_cast<int>(records.size() + 1),
                source.getAccountNumber(),
                "Withdrawal",
                amountCents,
                date,
                source.getBalance()
            });
        }
        // Otherwise, generate a valid deposit
        else {
            if (!source.deposit(amountCents)) {
                throw std::runtime_error("Deposit failed");
            }

            records.push_back({
                static_cast<int>(records.size() + 1),
                source.getAccountNumber(),
                "Deposit",
                amountCents,
                date,
                source.getBalance()
            });
        }
    }

    return records;
}
