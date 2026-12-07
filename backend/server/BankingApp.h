#pragma once

// BankingApp holds everything the web dashboard talks to:
//   - customer accounts (CustomerRegistry + BankingOperationService)
//   - the transaction data structures we compare
//       * DoublyLinkedList       -> linear search, O(n)
//       * vectors sorted by ID, customer and amount -> binary search, O(log n)
//   - saving every banking operation to disk so it survives a restart
//
// Every public method returns an ApiResult (HTTP status + JSON text),
// so server.cpp only has to pass requests in and send results back.

#include "BankingActivityStore.h"
#include "BankingOperationService.h"
#include "BankingRecordBuilder.h"
#include "CustomerRegistry.h"
#include "DoublyLinkedList.h"
#include "Transaction.h"

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

struct ApiResult {
    int status;        // HTTP status code (200, 400, 404, ...)
    std::string json;  // response body
};

// Where the banking data lives on disk.
struct BankingDataPaths {
    std::string datasetCsv;    // original Kaggle dataset (read only, never changed)
    std::string journal;       // source of truth: one line per banking operation
    std::string activityCsv;   // readable log of deposits / withdrawals / transfers
    std::string generatedCsv;  // new transactions in the same format as the dataset
    std::string balancesCsv;   // snapshot of every customer's current balances
};

class BankingApp {
public:
    // Loads the dataset, replays saved operations and builds
    // the search structures. Throws std::runtime_error on failure.
    explicit BankingApp(const BankingDataPaths& paths);

    ApiResult status();
    ApiResult customer(const std::string& customerIdText);

    ApiResult deposit(const std::string& customerIdText,
                      const std::string& account,
                      const std::string& amountText);

    ApiResult withdraw(const std::string& customerIdText,
                       const std::string& account,
                       const std::string& amountText);

    ApiResult transfer(const std::string& customerIdText,
                       const std::string& fromAccount,
                       const std::string& toAccount,
                       const std::string& amountText);

    ApiResult search(const std::string& mode,
                     const std::string& valueText,
                     const std::string& condition);

private:
    // One row of a customer's banking history.
    struct ActivityEntry {
        int transactionId;
        std::string accountType;      // "checking" or "savings"
        std::string action;           // Deposit, Withdrawal, Transfer Out, Transfer In
        long long signedAmountCents;  // negative when money leaves the account
        long long balanceAfterCents;
        int relatedTransactionId;     // the other half of a transfer, else 0
        std::string timestamp;
    };

    enum class Operation { Deposit, Withdraw, Transfer };

    ApiResult runOperation(Operation operation,
                           const std::string& customerIdText,
                           const std::string& fromAccount,
                           const std::string& toAccount,
                           const std::string& amountText);

    void replayJournal();
    void rememberActivity(const BankingSavedRecords& record);
    void addSearchableTransaction(const Transaction& transaction);
    std::string customerJson(const CustomerAccount& customer) const;

    BankingDataPaths paths_;
    std::mutex mutex_;  // the HTTP server is multi-threaded

    // Data structures used by the algorithms.
    DoublyLinkedList list_;                 // original order, linear search
    std::vector<Transaction> byId_;         // sorted by transaction ID
    std::vector<Transaction> byCustomer_;   // sorted by customer ID
    std::vector<Transaction> byAmount_;     // sorted by amount

    std::unique_ptr<CustomerRegistry> registry_;
    std::unique_ptr<BankingOperationService> service_;
    std::map<int, std::vector<ActivityEntry>> activity_;

    int nextTransactionId_ = 1;
    int originalMaxId_ = 0;
    std::size_t originalCount_ = 0;
    std::size_t replayedOperations_ = 0;

    // Startup timings (milliseconds), shown in the dashboard.
    double loadMs_ = 0;
    double sortByIdMs_ = 0;
    double sortByCustomerMs_ = 0;
    double sortByAmountMs_ = 0;
};
