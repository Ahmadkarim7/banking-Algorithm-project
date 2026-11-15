#include <chrono>
#include "CSVLoader.h"
#include "DoublyLinkedList.h"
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

return 0;
}
