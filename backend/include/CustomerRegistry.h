#pragma once

#include "CustomerAccount.h"
#include "AccountBalanceStore.h"
#include "AccountBalanceLoader.h"
#include "Transaction.h"

#include <algorithm>
#include <vector>

class CustomerRegistry {
private:
    std::vector<CustomerAccount> customers;

public:
    explicit CustomerRegistry(
        const std::vector<Transaction>& transactions
    ) {
        std::vector<int> ids;

        for (const Transaction& transaction : transactions) {
            if (transaction.customerId > 0) {
                ids.push_back(transaction.customerId);
            }
        }

        // Sort IDs and remove duplicates
        std::sort(ids.begin(), ids.end());
        ids.erase(
            std::unique(ids.begin(), ids.end()),
            ids.end()
        );

        // Create accounts only for existing customers
        customers.reserve(ids.size());

        for (int id : ids) {
            customers.emplace_back(id);
        }
    }

    CustomerAccount* findCustomer(int id) {
        auto it = std::lower_bound(
            customers.begin(),
            customers.end(),
            id,
            [](const CustomerAccount& customer, int value) {
                return customer.customerId < value;
            }
        );

        if (it == customers.end() || it->customerId != id) {
            return nullptr;
        }

        return &(*it);
    }

    std::size_t size() const {
        return customers.size();
    }

    // Save all registered customer balances.
    bool saveBalances(const std::string& filename) const {
        return saveAccountBalances(customers, filename);
    }

    // Restore balances for existing registered customers.
    bool restoreBalances(const std::string& filename) {
        return loadAccountBalances(customers, filename);
    }
};
