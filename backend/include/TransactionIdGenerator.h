#pragma once

#include "Transaction.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

// Find the next available transaction ID without
// changing the original dataset.
inline int nextTransactionId(
    const std::vector<Transaction>& originalTransactions,
    const std::string& activityFile,
    const std::string& generatedFile
) {
    int maximumId = 0;

    // Check IDs already loaded from the original dataset.
    for (const auto& transaction : originalTransactions) {
        maximumId = std::max(
            maximumId, transaction.transactionId
        );
    }

    // Check previously saved transaction IDs.
    auto checkFile = [&](const std::string& filename) {
        if (!std::filesystem::exists(filename)) {
            return;
        }

        std::ifstream file(filename);

        if (!file) {
            throw std::runtime_error(
                "Cannot open transaction file: " + filename
            );
        }

        std::string line;

        // Skip CSV header.
        std::getline(file, line);

        while (std::getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            std::size_t comma = line.find(',');
            std::string idText = line.substr(0, comma);

            std::size_t used = 0;
            long long id = std::stoll(idText, &used);

            if (used != idText.size() ||
                id <= 0 ||
                id > std::numeric_limits<int>::max()) {
                throw std::runtime_error(
                    "Invalid saved transaction ID"
                );
            }

            maximumId = std::max(
                maximumId, static_cast<int>(id)
            );
        }

        if (file.bad()) {
            throw std::runtime_error(
                "Error reading transaction file"
            );
        }
    };

    checkFile(activityFile);
    checkFile(generatedFile);

    if (maximumId == std::numeric_limits<int>::max()) {
        throw std::overflow_error(
            "No available transaction IDs"
        );
    }

    return maximumId + 1;
}
