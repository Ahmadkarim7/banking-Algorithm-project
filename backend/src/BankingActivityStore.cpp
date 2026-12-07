#include "BankingActivityStore.h"

#include <filesystem>
#include <fstream>
#include <string>

bool appendBankingActivity(
    const BankingActivityRecord& record,
    const std::string& filename
) {
    // Validate the record before saving.
    if (record.transactionId <= 0 ||
        record.customerId <= 0 ||
        record.accountNumber.empty() ||
        record.amountCents <= 0 ||
        record.balanceAfterCents < 0 ||
        record.relatedTransactionId < 0) {
        return false;
    }

    // Allow only known banking actions.
    if (record.action != "Deposit" &&
        record.action != "Withdrawal" &&
        record.action != "Transfer Out" &&
        record.action != "Transfer In") {
        return false;
    }

    // Account numbers must be safe CSV values.
    if (record.accountNumber.find_first_not_of(
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789-_"
        ) != std::string::npos) {
        return false;
    }

    namespace fs = std::filesystem;
    fs::path path(filename);
    std::error_code error;

    if (path.has_parent_path()) {
        fs::create_directories(path.parent_path(), error);

        if (error) {
            return false;
        }
    }

    bool newFile = !fs::exists(path);

    if (!newFile) {
        newFile = fs::file_size(path, error) == 0;

        if (error) {
            return false;
        }
    }

    std::ofstream file(filename, std::ios::app);

    if (!file) {
        return false;
    }

    if (newFile) {
        file << "transaction_id,customer_id,"
             << "account_number,action,amount_cents,"
             << "balance_after_cents,related_transaction_id\n";
    }

    file << record.transactionId << ","
         << record.customerId << ","
         << record.accountNumber << ","
         << record.action << ","
         << record.amountCents << ","
         << record.balanceAfterCents << ","
         << record.relatedTransactionId << "\n";

    file.flush();
    return file.good();
}
