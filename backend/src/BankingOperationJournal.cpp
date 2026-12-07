
#include "BankingOperationJournal.h"
#include "BankingOperationBatch.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

bool appendBankingOperationJournal(
    const std::vector<BankingSavedRecords>& records,
    const std::string& filename
) {
    // Reject incomplete or inconsistent operations.
    if (filename.empty() ||
        !validateBankingOperationBatch(records)) {
        return false;
    }

    // Protect the journal's field separators.
    for (const auto& record : records) {
        const auto& timestamp =
            record.searchable.transactionTimestamp;

        if (timestamp.empty() ||
            timestamp.find_first_of(",|\r\n\"")
                != std::string::npos ||
            record.searchable.year < 1970 ||
            record.searchable.month < 1 ||
            record.searchable.month > 12) {
            return false;
        }
    }

    namespace fs = std::filesystem;

    fs::path destination(filename);
    fs::path temporary = destination;
    temporary += ".tmp";

    std::error_code error;

    if (destination.has_parent_path()) {
        fs::create_directories(
            destination.parent_path(), error
        );

        if (error) {
            return false;
        }
    }

    bool exists = fs::exists(destination, error);

    if (error) {
        return false;
    }

    std::ifstream previous;

    if (exists) {
        if (!fs::is_regular_file(destination)) {
            return false;
        }

        previous.open(destination, std::ios::binary);

        if (!previous) {
            return false;
        }

        // Reject an existing journal ending in an
        // incomplete line.
        previous.seekg(0, std::ios::end);
        auto size = previous.tellg();

        if (size < 0) {
            return false;
        }

        if (size > 0) {
            previous.seekg(-1, std::ios::end);

            char lastCharacter = 0;
            previous.get(lastCharacter);

            if (!previous || lastCharacter != '\n') {
                return false;
            }
        }

        previous.clear();
        previous.seekg(0);
    }

    // Build the updated journal separately.
    std::ofstream output(
        temporary,
        std::ios::binary | std::ios::trunc
    );

    if (!output) {
        return false;
    }

    if (exists) {
        output << previous.rdbuf();

        if (!output || previous.bad()) {
            output.close();
            fs::remove(temporary, error);
            return false;
        }
    }

    // One line represents one complete operation.
    // The first value is the number of records.
    output << records.size();

    for (const auto& record : records) {
        const auto& a = record.activity;
        const auto& t = record.searchable;

        output << "|"
               << a.transactionId << ","
               << a.customerId << ","
               << a.accountNumber << ","
               << a.action << ","
               << a.amountCents << ","
               << a.balanceAfterCents << ","
               << a.relatedTransactionId << ","
               << t.transactionTimestamp << ","
               << t.year << ","
               << t.month;
    }

    output << '\n';
    output.flush();

    bool written = output.good();
    output.close();

    if (!written || !output.good()) {
        fs::remove(temporary, error);
        return false;
    }

    // Replace the previous journal only after
    // writing the complete updated version.
    fs::rename(temporary, destination, error);

    if (error) {
        std::error_code cleanupError;
        fs::remove(temporary, cleanupError);
        return false;
    }

    return true;
}
