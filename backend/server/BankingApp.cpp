#include "BankingApp.h"

#include "AccountBalanceStore.h"
#include "Algorithms.h"
#include "AmountSearch.h"
#include "BankingOperationJournal.h"
#include "CSVLoader.h"
#include "CustomerSearch.h"
#include "GeneratedTransactionStore.h"
#include "TransactionIdGenerator.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <stdexcept>

namespace {

using Clock = std::chrono::steady_clock;

double millisecondsSince(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(
        Clock::now() - start
    ).count();
}

// ---------- small JSON helpers ----------

std::string quote(const std::string& text) {
    std::string out = "\"";

    for (char c : text) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buffer[8];
                    std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
                    out += buffer;
                } else {
                    out += c;
                }
        }
    }

    return out + "\"";
}

std::string number(double value, int decimals = 4) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(decimals) << value;
    return out.str();
}

ApiResult error(int status, const std::string& message) {
    return {status, "{\"error\":" + quote(message) + "}"};
}

// ---------- input parsing (never trust the browser) ----------

// Accepts "1" .. "2147483647" only.
std::optional<int> parsePositiveInt(const std::string& text) {
    if (text.empty() || text.size() > 10 || text[0] == '0') {
        return std::nullopt;
    }

    for (char c : text) {
        if (c < '0' || c > '9') {
            return std::nullopt;
        }
    }

    long long value = std::stoll(text);

    if (value > std::numeric_limits<int>::max()) {
        return std::nullopt;
    }

    return static_cast<int>(value);
}

// Converts "12", "12.5" or "12.50" into integer cents (1250).
// Uses only integer math, so there are no rounding errors.
std::optional<long long> parseDollarsToCents(const std::string& text) {
    std::size_t dot = text.find('.');
    std::string whole = text.substr(0, dot);
    std::string fraction =
        dot == std::string::npos ? "" : text.substr(dot + 1);

    if (whole.empty() || whole.size() > 13 ||
        (dot != std::string::npos &&
         (fraction.empty() || fraction.size() > 2))) {
        return std::nullopt;
    }

    for (char c : whole + fraction) {
        if (c < '0' || c > '9') {
            return std::nullopt;
        }
    }

    while (fraction.size() < 2) {
        fraction += '0';
    }

    long long cents =
        std::stoll(whole) * 100 + std::stoll(fraction);

    if (cents <= 0) {
        return std::nullopt;
    }

    return cents;
}

std::string displayName(const std::string& accountType) {
    return accountType == "checking" ? "Checking" : "Savings";
}

// 59999 -> "59,999"
std::string withCommas(long long value) {
    std::string digits = std::to_string(value);

    for (int i = static_cast<int>(digits.size()) - 3; i > 0; i -= 3) {
        digits.insert(static_cast<std::size_t>(i), ",");
    }

    return digits;
}

// 800000 -> "$8,000.00"
std::string formatDollars(long long cents) {
    std::ostringstream out;
    out << "$" << withCommas(cents / 100) << "."
        << std::setw(2) << std::setfill('0') << cents % 100;
    return out.str();
}

// Local time without commas, safe for our CSV files.
std::string currentTimestamp(int& year, int& month) {
    std::time_t now = std::time(nullptr);
    std::tm local{};
#if defined(_WIN32)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    year = local.tm_year + 1900;
    month = local.tm_mon + 1;

    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &local);
    return buffer;
}

std::string transactionJson(const Transaction& t) {
    std::ostringstream out;
    out << "{\"id\":" << t.transactionId
        << ",\"customerId\":" << t.customerId
        << ",\"timestamp\":" << quote(t.transactionTimestamp)
        << ",\"amountCents\":" << transactionAmountCents(t)
        << ",\"category\":" << quote(t.merchantCategory)
        << ",\"isFraud\":" << (t.isFraud ? "true" : "false")
        << "}";
    return out.str();
}

// Average running time of one search, in microseconds.
//
// Fast searches (binary search) run 100 times, like the benchmark
// helpers. Slow searches (a full linked-list scan of 1M nodes takes
// ~30 ms) stop early once about 250 ms have passed, so the dashboard
// stays responsive. At least 3 runs are always averaged.
struct Measurement {
    double averageUs;
    int runs;
};

template <typename SearchFunction>
Measurement averageMicroseconds(SearchFunction search) {
    constexpr int maxRuns = 100;
    constexpr int minRuns = 3;
    constexpr double budgetUs = 250000.0;

    int runs = 0;
    auto start = Clock::now();
    double elapsedUs = 0;

    while (runs < maxRuns) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        search();
        std::atomic_signal_fence(std::memory_order_seq_cst);
        ++runs;

        elapsedUs = std::chrono::duration<double, std::micro>(
            Clock::now() - start).count();

        if (runs >= minRuns && elapsedUs >= budgetUs) {
            break;
        }
    }

    return {elapsedUs / runs, runs};
}

std::string timingJson(const Measurement& linear,
                       const Measurement& vector,
                       bool resultsMatch) {
    std::ostringstream out;
    out << "\"linearUs\":" << number(linear.averageUs)
        << ",\"linearRuns\":" << linear.runs
        << ",\"vectorUs\":" << number(vector.averageUs)
        << ",\"vectorRuns\":" << vector.runs
        << ",\"resultsMatch\":" << (resultsMatch ? "true" : "false");
    return out.str();
}

bool lessByAmount(const Transaction& a, const Transaction& b) {
    return transactionAmountCents(a) < transactionAmountCents(b);
}

bool lessByCustomer(const Transaction& a, const Transaction& b) {
    return a.customerId < b.customerId;
}

}  // namespace

// =====================================================================
// Startup
// =====================================================================

BankingApp::BankingApp(const BankingDataPaths& paths)
    : paths_(paths)
{
    auto start = Clock::now();

    // 1. Load the original dataset (never modified).
    byId_ = loadTransactions(paths_.datasetCsv);

    if (byId_.empty()) {
        throw std::runtime_error(
            "No transactions loaded from " + paths_.datasetCsv);
    }

    originalCount_ = byId_.size();

    for (const Transaction& t : byId_) {
        originalMaxId_ = std::max(originalMaxId_, t.transactionId);
    }

    // 2. Create checking + savings accounts for every customer.
    registry_ = std::make_unique<CustomerRegistry>(byId_);

    // 3. Re-apply every saved banking operation from the journal.
    replayJournal();

    nextTransactionId_ = std::max(
        nextTransactionId_,
        nextTransactionId(byId_, paths_.activityCsv, paths_.generatedCsv)
    );

    loadMs_ = millisecondsSince(start);

    // 4. Linked list keeps the original (unsorted) order.
    for (const Transaction& t : byId_) {
        list_.pushBack(t);
    }

    // 5. Sorted vectors for binary search. This preparation is
    //    done once and reported separately from search times.
    auto sortStart = Clock::now();
    byCustomer_ = sortByCustomerId(byId_);
    sortByCustomerMs_ = millisecondsSince(sortStart);

    sortStart = Clock::now();
    byAmount_ = prepareAmountSearchVector(byId_);
    sortByAmountMs_ = millisecondsSince(sortStart);

    sortStart = Clock::now();
    Algorithms::mergeSort(byId_, Algorithms::SortField::ID);
    sortByIdMs_ = millisecondsSince(sortStart);

    // 6. The team's banking service performs the balance changes.
    service_ = std::make_unique<BankingOperationService>(
        *registry_,
        byId_,
        BankingStoragePaths{
            paths_.balancesCsv,
            paths_.activityCsv,
            paths_.generatedCsv
        }
    );
}

// The journal is the source of truth. Each line is one complete
// operation: "<count>|<record>|<record>" where a record is
// id,customer,account,action,cents,balanceAfter,related,timestamp,year,month
void BankingApp::replayJournal() {
    std::ifstream file(paths_.journal);

    if (!file) {
        return;  // nothing saved yet
    }

    std::string line;
    int lineNumber = 0;

    auto fail = [&](const std::string& why) {
        throw std::runtime_error(
            "Invalid journal " + paths_.journal + " line " +
            std::to_string(lineNumber) + ": " + why);
    };

    while (std::getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        std::vector<std::string> parts;
        std::stringstream pieces(line);
        std::string piece;

        while (std::getline(pieces, piece, '|')) {
            parts.push_back(piece);
        }

        if (parts.size() < 2 ||
            parts[0] != std::to_string(parts.size() - 1)) {
            fail("wrong record count");
        }

        for (std::size_t i = 1; i < parts.size(); ++i) {
            std::vector<std::string> f;
            std::stringstream fields(parts[i]);
            std::string field;

            while (std::getline(fields, field, ',')) {
                f.push_back(field);
            }

            if (f.size() != 10) {
                fail("expected 10 fields");
            }

            std::optional<BankingSavedRecords> record;

            try {
                record = buildBankingRecords(
                    std::stoi(f[0]), std::stoi(f[1]), f[2], f[3],
                    std::stoll(f[4]), std::stoll(f[5]), std::stoi(f[6]),
                    f[7], std::stoi(f[8]), std::stoi(f[9]));
            } catch (const std::exception&) {
                fail("bad number");
            }

            if (!record) {
                fail("record did not pass validation");
            }

            const BankingActivityRecord& a = record->activity;
            CustomerAccount* customer = registry_->findCustomer(a.customerId);

            if (customer == nullptr) {
                fail("unknown customer " + std::to_string(a.customerId));
            }

            BankAccount& account =
                a.accountNumber.rfind("CHK-", 0) == 0
                    ? customer->checking
                    : customer->savings;

            // Move the balance to the saved "balance after" value.
            long long difference =
                a.balanceAfterCents - account.getBalance();

            bool ok = difference >= 0
                ? (difference == 0 || account.deposit(difference))
                : account.withdraw(-difference);

            if (!ok) {
                fail("could not restore balance");
            }

            rememberActivity(*record);
            byId_.push_back(record->searchable);
            nextTransactionId_ =
                std::max(nextTransactionId_, a.transactionId + 1);
        }

        ++replayedOperations_;
    }
}

void BankingApp::rememberActivity(const BankingSavedRecords& record) {
    const BankingActivityRecord& a = record.activity;
    bool outgoing =
        a.action == "Withdrawal" || a.action == "Transfer Out";

    activity_[a.customerId].push_back({
        a.transactionId,
        a.accountNumber.rfind("CHK-", 0) == 0 ? "checking" : "savings",
        a.action,
        outgoing ? -a.amountCents : a.amountCents,
        a.balanceAfterCents,
        a.relatedTransactionId,
        record.searchable.transactionTimestamp
    });
}

// New transactions become searchable immediately.
void BankingApp::addSearchableTransaction(const Transaction& t) {
    list_.pushBack(t);

    // New IDs are always the largest, so byId_ stays sorted.
    byId_.push_back(t);

    byCustomer_.insert(
        std::upper_bound(byCustomer_.begin(), byCustomer_.end(), t,
                         lessByCustomer),
        t);

    byAmount_.insert(
        std::upper_bound(byAmount_.begin(), byAmount_.end(), t,
                         lessByAmount),
        t);
}

// =====================================================================
// API: status
// =====================================================================

ApiResult BankingApp::status() {
    std::lock_guard<std::mutex> lock(mutex_);

    std::ostringstream out;
    out << "{\"status\":\"ok\""
        << ",\"transactions\":" << list_.size()
        << ",\"datasetTransactions\":" << originalCount_
        << ",\"bankingTransactions\":" << list_.size() - originalCount_
        << ",\"customers\":" << registry_->size()
        << ",\"restoredOperations\":" << replayedOperations_
        << ",\"loadMs\":" << number(loadMs_, 1)
        << ",\"preparation\":["
        << "{\"vector\":\"Sorted by transaction ID\",\"algorithm\":\"Merge Sort\",\"ms\":"
        << number(sortByIdMs_, 1) << "},"
        << "{\"vector\":\"Sorted by customer ID\",\"algorithm\":\"std::sort\",\"ms\":"
        << number(sortByCustomerMs_, 1) << "},"
        << "{\"vector\":\"Sorted by amount\",\"algorithm\":\"std::sort\",\"ms\":"
        << number(sortByAmountMs_, 1) << "}"
        << "]}";

    return {200, out.str()};
}

// =====================================================================
// API: customer lookup
// =====================================================================

std::string BankingApp::customerJson(const CustomerAccount& customer) const {
    std::ostringstream out;
    int id = customer.customerId;

    out << "{\"customerId\":" << id
        << ",\"accounts\":{"
        << "\"checking\":{\"accountNumber\":"
        << quote(customer.checking.getAccountNumber())
        << ",\"balanceCents\":" << customer.checking.getBalance() << "},"
        << "\"savings\":{\"accountNumber\":"
        << quote(customer.savings.getAccountNumber())
        << ",\"balanceCents\":" << customer.savings.getBalance() << "}}";

    // Banking activity (oldest first; the browser can reverse it).
    out << ",\"activity\":[";
    auto found = activity_.find(id);

    if (found != activity_.end()) {
        bool first = true;

        for (const ActivityEntry& e : found->second) {
            out << (first ? "" : ",")
                << "{\"id\":" << e.transactionId
                << ",\"timestamp\":" << quote(e.timestamp)
                << ",\"account\":" << quote(e.accountType)
                << ",\"action\":" << quote(e.action)
                << ",\"amountCents\":" << e.signedAmountCents
                << ",\"balanceAfterCents\":" << e.balanceAfterCents
                << ",\"relatedTransactionId\":" << e.relatedTransactionId
                << "}";
            first = false;
        }
    }
    out << "]";

    // Card transactions for this customer from the original dataset.
    auto range = std::equal_range(
        byCustomer_.begin(), byCustomer_.end(),
        Transaction{0, id, "", 0.0, "", false, 0, 0},
        lessByCustomer);

    std::vector<const Transaction*> purchases;

    for (auto it = range.first; it != range.second; ++it) {
        if (it->transactionId <= originalMaxId_) {
            purchases.push_back(&*it);
        }
    }

    std::sort(purchases.begin(), purchases.end(),
              [](const Transaction* a, const Transaction* b) {
                  return a->transactionTimestamp > b->transactionTimestamp;
              });

    out << ",\"datasetTransactionCount\":" << purchases.size()
        << ",\"datasetTransactions\":[";

    for (std::size_t i = 0; i < purchases.size() && i < 10; ++i) {
        out << (i ? "," : "") << transactionJson(*purchases[i]);
    }

    out << "]}";
    return out.str();
}

ApiResult BankingApp::customer(const std::string& customerIdText) {
    std::optional<int> id = parsePositiveInt(customerIdText);

    if (!id) {
        return error(400, "Enter a positive whole-number customer ID.");
    }

    std::lock_guard<std::mutex> lock(mutex_);

    // Time linked-list linear search vs. vector binary search.
    const Transaction* linearResult = nullptr;
    const Transaction* binaryResult = nullptr;
    volatile int searchId = *id;

    Measurement linear = averageMicroseconds([&] {
        linearResult = list_.findByCustomerId(searchId);
    });
    Measurement binary = averageMicroseconds([&] {
        binaryResult = binarySearchCustomer(byCustomer_, searchId);
    });

    std::ostringstream search;
    search << "{" << timingJson(linear, binary,
                                (linearResult != nullptr) ==
                                (binaryResult != nullptr))
           << ",\"listSize\":" << list_.size() << "}";

    CustomerAccount* customer = registry_->findCustomer(*id);

    if (customer == nullptr) {
        return {404,
                "{\"error\":" +
                quote("Customer #" + std::to_string(*id) +
                      " was not found. Valid IDs are 1 to " +
                      withCommas(byCustomer_.back().customerId) + ".") +
                ",\"search\":" + search.str() + "}"};
    }

    return {200,
            "{\"customer\":" + customerJson(*customer) +
            ",\"search\":" + search.str() + "}"};
}

// =====================================================================
// API: deposit / withdraw / transfer
// =====================================================================

ApiResult BankingApp::deposit(const std::string& customerIdText,
                              const std::string& account,
                              const std::string& amountText) {
    return runOperation(Operation::Deposit, customerIdText,
                        account, "", amountText);
}

ApiResult BankingApp::withdraw(const std::string& customerIdText,
                               const std::string& account,
                               const std::string& amountText) {
    return runOperation(Operation::Withdraw, customerIdText,
                        account, "", amountText);
}

ApiResult BankingApp::transfer(const std::string& customerIdText,
                               const std::string& fromAccount,
                               const std::string& toAccount,
                               const std::string& amountText) {
    return runOperation(Operation::Transfer, customerIdText,
                        fromAccount, toAccount, amountText);
}

ApiResult BankingApp::runOperation(Operation operation,
                                   const std::string& customerIdText,
                                   const std::string& fromAccount,
                                   const std::string& toAccount,
                                   const std::string& amountText) {
    // ---- 1. Validate input ----
    std::optional<int> customerId = parsePositiveInt(customerIdText);
    if (!customerId) {
        return error(400, "Enter a positive whole-number customer ID.");
    }

    std::optional<long long> amount = parseDollarsToCents(amountText);
    if (!amount) {
        return error(400,
            "Enter an amount greater than $0.00 with up to two decimal places.");
    }

    auto validAccount = [](const std::string& a) {
        return a == "checking" || a == "savings";
    };

    if (!validAccount(fromAccount) ||
        (operation == Operation::Transfer && !validAccount(toAccount))) {
        return error(400, "Select a valid account (checking or savings).");
    }

    if (operation == Operation::Transfer && fromAccount == toAccount) {
        return error(400, "Choose two different accounts for a transfer.");
    }

    std::lock_guard<std::mutex> lock(mutex_);

    CustomerAccount* customer = registry_->findCustomer(*customerId);
    if (customer == nullptr) {
        return error(404, "Customer #" + std::to_string(*customerId) +
                          " was not found.");
    }

    BankAccount& source =
        fromAccount == "checking" ? customer->checking : customer->savings;
    BankAccount& destination =
        toAccount == "checking" ? customer->checking : customer->savings;

    if (operation != Operation::Deposit && source.getBalance() < *amount) {
        return error(422, "Insufficient funds. " + displayName(fromAccount) +
                          " balance is " + formatDollars(source.getBalance()) + ".");
    }

    // ---- 2. Update balances in memory (team's BankingOperationService) ----
    bool applied = false;

    switch (operation) {
        case Operation::Deposit:
            applied = service_->deposit(*customerId, fromAccount, *amount);
            break;
        case Operation::Withdraw:
            applied = service_->withdraw(*customerId, fromAccount, *amount);
            break;
        case Operation::Transfer:
            applied = service_->transfer(*customerId, fromAccount, toAccount, *amount);
            break;
    }

    if (!applied) {
        return error(400, "This operation was rejected. Check the amount and accounts.");
    }

    auto undo = [&]() {
        switch (operation) {
            case Operation::Deposit:  source.withdraw(*amount); break;
            case Operation::Withdraw: source.deposit(*amount); break;
            case Operation::Transfer: destination.transferTo(source, *amount); break;
        }
    };

    // ---- 3. Build the saved records ----
    int year = 0;
    int month = 0;
    std::string timestamp = currentTimestamp(year, month);
    std::vector<BankingSavedRecords> records;

    auto build = [&](int id, BankAccount& account, const std::string& action,
                     int relatedId) {
        auto record = buildBankingRecords(
            id, *customerId, account.getAccountNumber(), action, *amount,
            account.getBalance(), relatedId, timestamp, year, month);

        if (record) {
            records.push_back(*record);
        }
        return record.has_value();
    };

    int firstId = nextTransactionId_;
    bool built = false;

    switch (operation) {
        case Operation::Deposit:
            built = build(firstId, source, "Deposit", 0);
            break;
        case Operation::Withdraw:
            built = build(firstId, source, "Withdrawal", 0);
            break;
        case Operation::Transfer:
            built = build(firstId, source, "Transfer Out", firstId + 1) &&
                    build(firstId + 1, destination, "Transfer In", firstId);
            break;
    }

    // ---- 4. Save to the journal first. If that fails, undo. ----
    if (!built || !appendBankingOperationJournal(records, paths_.journal)) {
        undo();
        return error(500, "Could not save the operation to disk. Nothing was changed.");
    }

    nextTransactionId_ += static_cast<int>(records.size());

    // ---- 5. Update the readable CSV files ----
    bool csvOk = true;

    for (const BankingSavedRecords& r : records) {
        csvOk &= appendBankingActivity(r.activity, paths_.activityCsv);
        csvOk &= appendGeneratedTransaction(r.searchable, paths_.generatedCsv);
    }

    csvOk &= registry_->saveBalances(paths_.balancesCsv);

    if (!csvOk) {
        std::cerr << "Warning: operation saved to the journal, but a CSV "
                     "export could not be written.\n";
    }

    // ---- 6. Make the new transactions visible ----
    for (const BankingSavedRecords& r : records) {
        rememberActivity(r);
        addSearchableTransaction(r.searchable);
    }

    // ---- 7. Respond ----
    std::string message;
    std::string dollars = formatDollars(*amount);

    switch (operation) {
        case Operation::Deposit:
            message = "Deposited " + dollars + " into " + displayName(fromAccount) + ".";
            break;
        case Operation::Withdraw:
            message = "Withdrew " + dollars + " from " + displayName(fromAccount) + ".";
            break;
        case Operation::Transfer:
            message = "Transferred " + dollars + " from " + displayName(fromAccount) +
                      " to " + displayName(toAccount) + ".";
            break;
    }

    return {200,
            "{\"message\":" + quote(message) +
            ",\"customer\":" + customerJson(*customer) + "}"};
}

// =====================================================================
// API: transaction search (Search Lab)
// =====================================================================

ApiResult BankingApp::search(const std::string& mode,
                             const std::string& valueText,
                             const std::string& condition) {
    std::ostringstream out;

    if (mode == "id") {
        std::optional<int> id = parsePositiveInt(valueText);
        if (!id) {
            return error(400, "Enter a positive whole-number transaction ID.");
        }

        std::lock_guard<std::mutex> lock(mutex_);

        const Transaction* found = nullptr;
        std::ptrdiff_t index = -1;
        volatile int searchId = *id;

        Measurement linear = averageMicroseconds([&] {
            found = list_.findById(searchId);
        });
        Measurement binary = averageMicroseconds([&] {
            index = Algorithms::binarySearchById(byId_, searchId);
        });

        std::size_t matches = found ? 1 : 0;

        out << "{\"mode\":\"id\""
            << ",\"matches\":" << matches
            << ",\"total\":" << list_.size()
            << ",\"percent\":" << number(100.0 * matches / list_.size(), 4)
            << "," << timingJson(linear, binary, (found != nullptr) == (index >= 0))
            << ",\"linearComplexity\":\"O(n)\""
            << ",\"vectorComplexity\":\"Binary search by ID: O(log n)\""
            << ",\"results\":[";

        if (found) {
            out << transactionJson(*found);
        }

        out << "]}";
        return {200, out.str()};
    }

    if (mode != "amount") {
        return error(400, "Search mode must be \"id\" or \"amount\".");
    }

    if (condition != "greater" && condition != "exact") {
        return error(400, "Search condition must be \"greater\" or \"exact\".");
    }

    // Amount 0 is allowed here ("greater than $0.00").
    std::optional<long long> cents =
        valueText == "0" || valueText == "0.0" || valueText == "0.00"
            ? std::optional<long long>(0)
            : parseDollarsToCents(valueText);

    if (!cents) {
        return error(400, "Enter a valid dollar amount with up to two decimal places.");
    }

    bool greaterThan = condition == "greater";

    std::lock_guard<std::mutex> lock(mutex_);

    std::size_t linearCount = 0;
    std::size_t vectorCount = 0;
    volatile long long threshold = *cents;

    Measurement linear = averageMicroseconds([&] {
        linearCount = list_.countByAmount(threshold, greaterThan);
    });
    Measurement vector = averageMicroseconds([&] {
        vectorCount = countVectorByAmount(byAmount_, threshold, greaterThan);
    });

    // First 25 matching records, taken from the sorted vector.
    auto first = std::lower_bound(
        byAmount_.begin(), byAmount_.end(), *cents,
        [](const Transaction& t, long long value) {
            return transactionAmountCents(t) < value;
        });
    auto afterLast = std::upper_bound(
        byAmount_.begin(), byAmount_.end(), *cents,
        [](long long value, const Transaction& t) {
            return value < transactionAmountCents(t);
        });

    auto begin = greaterThan ? afterLast : first;
    auto end = greaterThan ? byAmount_.end() : afterLast;

    out << "{\"mode\":\"amount\""
        << ",\"matches\":" << vectorCount
        << ",\"total\":" << list_.size()
        << ",\"percent\":"
        << number(100.0 * vectorCount / list_.size(), 4)
        << "," << timingJson(linear, vector, linearCount == vectorCount)
        << ",\"linearComplexity\":\"O(n)\""
        << ",\"vectorComplexity\":\"Binary search range count: O(log n)\""
        << ",\"results\":[";

    int shown = 0;
    for (auto it = begin; it != end && shown < 25; ++it, ++shown) {
        out << (shown ? "," : "") << transactionJson(*it);
    }

    out << "]}";
    return {200, out.str()};
}
