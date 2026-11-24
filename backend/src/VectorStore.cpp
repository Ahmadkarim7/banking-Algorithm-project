#include "VectorStore.h"
#include <algorithm>
#include <sstream>
#include <iostream>

// Add a transaction to the end of the vector
void VectorStore::pushBack(const Transaction& transaction) {
    transactions_.push_back(transaction);
}

// Search for a transaction using its ID
const Transaction* VectorStore::findById(int id) const {

    // Examine each transaction until we find a match
    for (const Transaction& transaction : transactions_) {
        if (transaction.transactionId == id) {
            return &transaction;
        }
    }
    // Return nullptr if the transaction doesn't exist
    return nullptr;
}
 // Return the number of transactions in the vector
std::size_t VectorStore::size() const {
    return transactions_.size();
}

// Remove a transaction using its ID
bool VectorStore::removeById(int id) {

    // Search for the matching transaction
    for (auto it = transactions_.begin(); it != transactions_.end(); ++it) {
        if (it->transactionId == id) {
            // Remove the matching transaction
            transactions_.erase(it);
            return true;
        }
    }
    // Transaction was not found
    return false;
}

 // Print all transactions in the vector
void VectorStore::print() const {

    for (const Transaction& transaction : transactions_) {
        std::cout << "ID " << transaction.transactionId << " | " << transaction.merchantCategory << " | " << transaction.amount << '\n';
    }
}

// Sort transactions by amount in ascending order
void VectorStore::sortByAmount() {
    std::sort(
        transactions_.begin(),
        transactions_.end(),
        [](const Transaction& a, const Transaction& b) {
            return a.amount < b.amount;
        }
    );
}
