#include "AccountBalanceStore.h"

#include <filesystem>
#include <fstream>
#include <system_error>

bool saveAccountBalances(
    const std::vector<CustomerAccount>& customers,
    const std::string& filename
) {
    namespace fs = std::filesystem;

    if (filename.empty()) {
        return false;
    }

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

    // Write a temporary snapshot first.
    std::ofstream file(temporary, std::ios::trunc);

    if (!file) {
        return false;
    }

    file << "customer_id,account_number,"
         << "account_type,balance_cents\n";

    for (const auto& customer : customers) {
        if (customer.customerId <= 0 ||
            customer.checking.getBalance() < 0 ||
            customer.savings.getBalance() < 0) {
            file.close();
            fs::remove(temporary, error);
            return false;
        }

        file << customer.customerId << ","
             << customer.checking.getAccountNumber()
             << ",checking,"
             << customer.checking.getBalance() << "\n";

        file << customer.customerId << ","
             << customer.savings.getAccountNumber()
             << ",savings,"
             << customer.savings.getBalance() << "\n";
    }

    file.flush();
    bool saved = file.good();
    file.close();

    if (!saved || !file.good()) {
        fs::remove(temporary, error);
        return false;
    }

    // Replace the previous snapshot only after
    // the new file has been written successfully.
    fs::rename(temporary, destination, error);

    if (error) {
        fs::remove(temporary, error);
        return false;
    }

    return true;
}
