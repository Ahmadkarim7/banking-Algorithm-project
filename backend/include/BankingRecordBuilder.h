
#pragma once

#include "BankingActivityStore.h"
#include "Transaction.h"

#include <cmath>
#include <optional>
#include <string>

struct BankingSavedRecords {
    BankingActivityRecord activity;
    Transaction searchable;
};

inline std::optional<BankingSavedRecords> buildBankingRecords(
    int transactionId,
    int customerId,
    const std::string& accountNumber,
    const std::string& action,
    long long amountCents,
    long long balanceAfterCents,
    int relatedTransactionId,
    const std::string& timestamp,
    int year,
    int month
) {
    if (transactionId <= 0 ||
        customerId <= 0 ||
        amountCents <= 0 ||
        balanceAfterCents < 0 ||
        relatedTransactionId < 0 ||
        timestamp.empty() ||
        timestamp.find_first_of(",\r\n\"") != std::string::npos ||
        year < 1970 ||
        month < 1 ||
        month > 12) {
        return std::nullopt;
    }

    if (accountNumber != "CHK-" + std::to_string(customerId) &&
        accountNumber != "SAV-" + std::to_string(customerId)) {
        return std::nullopt;
    }

    bool incoming =
        action == "Deposit" || action == "Transfer In";

    bool outgoing =
        action == "Withdrawal" || action == "Transfer Out";

    if (!incoming && !outgoing) {
        return std::nullopt;
    }

    bool isTransfer =
        action == "Transfer In" || action == "Transfer Out";

    if (isTransfer) {
        if (relatedTransactionId <= 0 ||
            relatedTransactionId == transactionId) {
            return std::nullopt;
        }
    } else if (relatedTransactionId != 0) {
        return std::nullopt;
    }

    double dollars = static_cast<double>(amountCents) / 100.0;

    if (!std::isfinite(dollars)) {
        return std::nullopt;
    }

    if (outgoing) {
        dollars = -dollars;
    }

    BankingSavedRecords records{
        {
            transactionId,
            customerId,
            accountNumber,
            action,
            amountCents,
            balanceAfterCents,
            relatedTransactionId
        },
        {
            transactionId,
            customerId,
            timestamp,
            dollars,
            action,
            false,
            year,
            month
        }
    };

    return records;
}
