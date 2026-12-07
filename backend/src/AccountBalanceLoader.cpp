#include "AccountBalanceLoader.h"

#include <algorithm>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

bool loadAccountBalances(
    std::vector<CustomerAccount>& customers,
    const std::string& filename
) {
    std::ifstream file(filename);

    if (!file) {
        return false;
    }

    std::string line;

    if (!std::getline(file, line) ||
        line != "customer_id,account_number,"
                "account_type,balance_cents") {
        return false;
    }

    using Balances = std::pair<
        std::optional<long long>,
        std::optional<long long>
    >;

    std::map<int, Balances> saved;

    try {
        while (std::getline(file, line)) {
            if (std::count(line.begin(), line.end(), ',') != 3) {
                return false;
            }

            std::stringstream ss(line);
            std::string idText, account, type, balanceText;

            std::getline(ss, idText, ',');
            std::getline(ss, account, ',');
            std::getline(ss, type, ',');
            std::getline(ss, balanceText, ',');

            std::size_t idUsed = 0;
            std::size_t balanceUsed = 0;

            int id = std::stoi(idText, &idUsed);
            long long balance =
                std::stoll(balanceText, &balanceUsed);

            if (id <= 0 || balance < 0 ||
                idUsed != idText.size() ||
                balanceUsed != balanceText.size()) {
                return false;
            }

            auto& entry = saved[id];

            if (type == "checking" &&
                account == "CHK-" + std::to_string(id)) {
                if (entry.first.has_value()) {
                    return false;
                }

                entry.first = balance;
            }
            else if (type == "savings" &&
                     account == "SAV-" + std::to_string(id)) {
                if (entry.second.has_value()) {
                    return false;
                }

                entry.second = balance;
            }
            else {
                return false;
            }
        }
    }
    catch (const std::exception&) {
        return false;
    }

    if (file.bad() || saved.size() != customers.size()) {
        return false;
    }

    // Prepare all restored accounts before changing
    // the existing customer collection.
    std::vector<CustomerAccount> restored;
    restored.reserve(customers.size());

    for (const auto& customer : customers) {
        auto it = saved.find(customer.customerId);

        if (it == saved.end() ||
            !it->second.first.has_value() ||
            !it->second.second.has_value()) {
            return false;
        }

        restored.emplace_back(
            customer.customerId,
            *it->second.first,
            *it->second.second
        );
    }

    // Update accounts only after every record passes.
    customers.swap(restored);
    return true;
}
