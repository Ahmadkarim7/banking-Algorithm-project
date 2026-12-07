
#pragma once

#include "BankingRecordBuilder.h"

#include <cmath>
#include <string>
#include <vector>

// Validate an entire banking operation before persistence.
inline bool validateBankingOperationBatch(
    const std::vector<BankingSavedRecords>& records
) {
    if (records.size() != 1 && records.size() != 2) {
        return false;
    }

    // Validate the relationship between activity
    // records and searchable transaction records.
    for (const auto& record : records) {
        const auto& activity = record.activity;
        const auto& searchable = record.searchable;

        if (activity.transactionId <= 0 ||
            activity.customerId <= 0 ||
            activity.amountCents <= 0 ||
            activity.balanceAfterCents < 0) {
            return false;
        }

        if (activity.transactionId != searchable.transactionId ||
            activity.customerId != searchable.customerId ||
            activity.action != searchable.merchantCategory) {
            return false;
        }

        bool incoming =
            activity.action == "Deposit" ||
            activity.action == "Transfer In";

        bool outgoing =
            activity.action == "Withdrawal" ||
            activity.action == "Transfer Out";

        if (!incoming && !outgoing) {
            return false;
        }

        if (activity.accountNumber !=
                "CHK-" + std::to_string(activity.customerId) &&
            activity.accountNumber !=
                "SAV-" + std::to_string(activity.customerId)) {
            return false;
        }

        // Ensure the searchable amount matches
        // the signed banking activity amount.
        long double expectedCents =
            incoming
                ? static_cast<long double>(activity.amountCents)
                : -static_cast<long double>(activity.amountCents);

        if (!std::isfinite(searchable.amount) ||
            std::fabs(
                static_cast<long double>(searchable.amount) * 100.0L
                - expectedCents
            ) > 0.01L) {
            return false;
        }
    }

    // A deposit or withdrawal has exactly one record.
    if (records.size() == 1) {
        const auto& activity = records[0].activity;

        return (
            activity.action == "Deposit" ||
            activity.action == "Withdrawal"
        ) && activity.relatedTransactionId == 0;
    }

    // A transfer must contain exactly one outgoing
    // and one incoming record.
    const BankingActivityRecord* outgoing = nullptr;
    const BankingActivityRecord* incoming = nullptr;

    for (const auto& record : records) {
        if (record.activity.action == "Transfer Out") {
            if (outgoing != nullptr) {
                return false;
            }
            outgoing = &record.activity;
        }
        else if (record.activity.action == "Transfer In") {
            if (incoming != nullptr) {
                return false;
            }
            incoming = &record.activity;
        }
        else {
            return false;
        }
    }

    if (outgoing == nullptr || incoming == nullptr) {
        return false;
    }

    return
        outgoing->customerId == incoming->customerId &&
        outgoing->accountNumber != incoming->accountNumber &&
        outgoing->amountCents == incoming->amountCents &&
        outgoing->transactionId != incoming->transactionId &&
        outgoing->relatedTransactionId == incoming->transactionId &&
        incoming->relatedTransactionId == outgoing->transactionId;
}
