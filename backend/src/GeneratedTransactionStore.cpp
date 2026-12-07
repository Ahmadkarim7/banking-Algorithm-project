#include "GeneratedTransactionStore.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>
#include <system_error>

bool appendGeneratedTransaction(
    const Transaction& transaction,
    const std::string& filename
) {
    if (filename.empty() ||
        transaction.transactionId <= 0 ||
        transaction.customerId <= 0 ||
        !std::isfinite(transaction.amount) ||
        transaction.amount == 0.0 ||
        transaction.year < 1970 ||
        transaction.month < 1 ||
        transaction.month > 12 ||
        transaction.transactionTimestamp.empty()) {
        return false;
    }

    // Permit only banking actions we explicitly support.
    const std::string& category =
        transaction.merchantCategory;

    if (category != "Deposit" &&
        category != "Withdrawal" &&
        category != "Transfer Out" &&
        category != "Transfer In") {
        return false;
    }

    // Prevent invalid CSV fields.
    if (transaction.transactionTimestamp.find_first_of(
            ",\r\n\"") != std::string::npos) {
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

    bool newFile = !fs::exists(path, error);

    if (error) {
        return false;
    }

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
             << "transaction_timestamp,amount,"
             << "merchant_category,is_fraud,year,month\n";
    }

    file << transaction.transactionId << ","
         << transaction.customerId << ","
         << transaction.transactionTimestamp << ","
         << std::fixed << std::setprecision(2)
         << transaction.amount << ","
         << transaction.merchantCategory << ","
         << (transaction.isFraud ? 1 : 0) << ","
         << transaction.year << ","
         << transaction.month << "\n";

    file.flush();

    return file.good();
}
