#pragma once
#include <string>

// Represents one transaction from our Kaggle dataset.
struct Transaction {
    int transactionId;
    int customerId;
    std::string transactionTimestamp;
    double amount;
    std::string merchantCategory;
    bool isFraud;
    int year;
    int month;
};