#include <chrono>
#include "CSVLoader.h"
#include "DoublyLinkedList.h"
#include "FraudDetector.h"
#include <iostream>

int main(int argc, char* argv[]) {

if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <path-to-transactions.csv>\n";
return 1;
}
// Step 1: Load transactions from Kaggle CSV
std::cout << "Loading transactions...\n";

std::vector<Transaction> transactions = loadTransactions(argv[1]);

// Step 2: Display how many records were loaded
std::cout << "Transactions loaded: " << transactions.size() << '\n';

// Check if loading was successful
if (transactions.empty()) {
    std::cerr << "No transactions loaded.\n";
return 1;
}

    // Step 3: Test our linked list using real CSV records
DoublyLinkedList history;

// Insert all transactions into our doubly linked list
for (const Transaction& transaction : transactions) {
    history.pushBack(transaction);
}

// Verify the number of linked-list nodes
std::cout << "Linked List transactions: " << history.size() << '\n';

std::cout << "\nLinked List Test:\n";
//history.print();

// Step 4: Test linear search
// Search for the last transaction
int searchID = transactions.back().transactionId;

// Start timer
auto start = std::chrono::steady_clock::now();

// Perform linear search
const Transaction* result = history.findById(searchID);

// Stop timer
auto end = std::chrono::steady_clock::now();

// Calculate elapsed time in milliseconds
double elapsedTime = std::chrono::duration<double, std::milli>(end - start).count();

if (result != nullptr) {
    std::cout << "Found ID " << searchID << ": " << result->merchantCategory << '\n';
}

std::cout << "Linear Search Time: " << elapsedTime << " ms\n";

// Step 5: Scan the entire dataset for potential fraud
std::cout << "\nStarting Fraud Scan...\n";

auto fraudStart = std::chrono::steady_clock::now();

FraudScanResult fraudResults = scanTransactions(transactions);

auto fraudEnd = std::chrono::steady_clock::now();

double fraudTime = std::chrono::duration<double, std::milli>( fraudEnd - fraudStart ).count();

// Display fraud scan results
std::cout << "Transactions Scanned: " << fraudResults.transactionsScanned << '\n';

std::cout << "Suspicious Transactions: " << fraudResults.suspiciousCount << '\n';

std::cout << "Dataset-Labeled Fraud Transactions: " << fraudResults.confirmedFraudCount << '\n';

std::cout << "Fraud Scan Time: " << fraudTime << " ms\n";

    // Display fraud detection accuracy counts
    std::cout << "\nFraud Detection Accuracy:\n";

    std::cout << "True Positives: " << fraudResults.truePositives << '\n';

    std::cout << "False Positives: " << fraudResults.falsePositives << '\n';

    std::cout << "True Negatives: " << fraudResults.trueNegatives << '\n';

    std::cout << "False Negatives: " << fraudResults.falseNegatives << '\n';

    // Precision: How many flagged transactions were actually fraud?
    double precision = 0.0;

    if (fraudResults.suspiciousCount > 0) {
        precision = 100.0 * fraudResults.truePositives / fraudResults.suspiciousCount;
    }

    // Recall: How many actual fraud cases did we detect?
    double recall = 0.0;

    if (fraudResults.confirmedFraudCount > 0) {
        recall = 100.0 * fraudResults.truePositives / fraudResults.confirmedFraudCount;
    }

    std::cout << "Precision: " << precision << "%\n";
    std::cout << "Recall: " << recall << "%\n";


return 0;
}