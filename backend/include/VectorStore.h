
#pragma once

#include <cstddef>
#include <vector>

#include "Transaction.h"

class VectorStore {
private:
    std::vector<Transaction> transactions_;

public:
    // Add a transaction
    void pushBack(const Transaction& transaction);

    // Search by transaction ID
    const Transaction* findById(int id) const;

    // Remove a transaction by ID
    bool removeById(int id);

    // Return the number of transactions
    std::size_t size() const;

    // Display transactions
    void print() const;

    // Sort transactions by amount (ascending)
    void sortByAmount();
};