
#include "CSVLoader.h"

#include <fstream>
#include <iostream>
#include <sstream>

std::vector<Transaction> loadTransactions(
    const std::string& filename
) {
    std::vector<Transaction> transactions;

    // Reserve space for 1 million transactions
    transactions.reserve(1000000);

    // Open the CSV file
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << '\n';
        return transactions;
    }

    std::string line;
    std::string field;

    // Skip the header row
    std::getline(file, line);

    // Read each transaction
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Transaction t{};

        try {
            // Transaction ID
            std::getline(ss, field, ',');
            t.transactionId = std::stoi(field);

            // Customer ID
            std::getline(ss, field, ',');
            t.customerId = std::stoi(field);

            // Timestamp
            std::getline(ss, t.transactionTimestamp, ',');

            // Amount
            std::getline(ss, field, ',');
            t.amount = std::stod(field);

            // Merchant category
            std::getline(ss, t.merchantCategory, ',');

            // Fraud status
            std::getline(ss, field, ',');
            t.isFraud = (std::stoi(field) == 1);

            // Year
            std::getline(ss, field, ',');
            t.year = std::stoi(field);

            // Month
            std::getline(ss, field, ',');
            t.month = std::stoi(field);

            // Add the transaction to our vector
            transactions.push_back(t);

        } catch (const std::exception& e) {
            std::cerr << "Skipping invalid CSV row: " << e.what() << '\n';
        }
    }

    return transactions;
}
