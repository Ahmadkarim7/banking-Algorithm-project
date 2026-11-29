#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include "Algorithms.h"

using namespace std;

// Helper function to create transactions
Transaction createTransaction(
    int id,
    double amount,
    const string& date)
{
    Transaction transaction{};

    transaction.transactionId = id;
    transaction.amount = amount;
    transaction.transactionTimestamp = date;

    return transaction;
}

int main()
{
    using Algorithms::SortField;

    vector<Transaction> transactions =
    {
        createTransaction(5, 500, "2026-11-05"),
        createTransaction(2, 300, "2026-11-03"),
        createTransaction(4, 100, "2026-11-01"),
        createTransaction(1, 400, "2026-11-04"),
        createTransaction(3, 200, "2026-11-02")
    };


    // Quick Sort tests
    vector<Transaction> quickData = {
        createTransaction(5, 500, "2026-11-05"),
        createTransaction(2, 300, "2026-11-03"),
        createTransaction(4, 100, "2026-11-01"),
        createTransaction(1, 400, "2026-11-04"),
        createTransaction(3, 200, "2026-11-02")
    };

    vector<Transaction> quickEmpty;
    Algorithms::quickSort(quickEmpty, SortField::ID);
    assert(quickEmpty.empty());

    vector<Transaction> quickSingle = {
        createTransaction(1, 100, "2026-11-01")
    };
    Algorithms::quickSort(quickSingle, SortField::ID);
    assert(quickSingle[0].transactionId == 1);

    Algorithms::quickSort(quickData, SortField::ID);
    for (size_t i = 1; i < quickData.size(); ++i) {
        assert(quickData[i - 1].transactionId <
               quickData[i].transactionId);
    }
    cout << "Quick Sort by ID passed\n";

    Algorithms::quickSort(quickData, SortField::Amount);
    for (size_t i = 1; i < quickData.size(); ++i) {
        assert(quickData[i - 1].amount <= quickData[i].amount);
    }
    cout << "Quick Sort by amount passed\n";

    Algorithms::quickSort(quickData, SortField::Date);
    for (size_t i = 1; i < quickData.size(); ++i) {
        assert(quickData[i - 1].transactionTimestamp <=
               quickData[i].transactionTimestamp);
    }
    cout << "Quick Sort by date passed\n";


    // Heap Sort tests
    vector<Transaction> heapData = {
        createTransaction(5, 500, "2026-11-05"),
        createTransaction(2, 300, "2026-11-03"),
        createTransaction(4, 100, "2026-11-01"),
        createTransaction(1, 400, "2026-11-04"),
        createTransaction(3, 200, "2026-11-02")
    };

    vector<Transaction> heapEmpty;
    Algorithms::heapSort(heapEmpty, SortField::ID);
    assert(heapEmpty.empty());

    vector<Transaction> heapSingle = {
        createTransaction(1, 100, "2026-11-01")
    };
    Algorithms::heapSort(heapSingle, SortField::ID);
    assert(heapSingle[0].transactionId == 1);
    cout << "Heap Sort empty and single tests passed\n";

    Algorithms::heapSort(heapData, SortField::ID);
    for (size_t i = 1; i < heapData.size(); ++i) {
        assert(heapData[i - 1].transactionId <
               heapData[i].transactionId);
    }
    cout << "Heap Sort by ID passed\n";

    Algorithms::heapSort(heapData, SortField::Amount);
    for (size_t i = 1; i < heapData.size(); ++i) {
        assert(heapData[i - 1].amount <= heapData[i].amount);
    }
    cout << "Heap Sort by amount passed\n";

    Algorithms::heapSort(heapData, SortField::Date);
    for (size_t i = 1; i < heapData.size(); ++i) {
        assert(heapData[i - 1].transactionTimestamp <=
               heapData[i].transactionTimestamp);
    }
    cout << "Heap Sort by date passed\n";

    vector<Transaction> heapDuplicates = {
        createTransaction(3, 100, "2026-11-01"),
        createTransaction(1, 100, "2026-11-01"),
        createTransaction(2, 100, "2026-11-01")
    };
    Algorithms::heapSort(heapDuplicates, SortField::Amount);
    for (size_t i = 0; i < heapDuplicates.size(); ++i) {
        assert(heapDuplicates[i].transactionId ==
               static_cast<int>(i + 1));
    }
    cout << "Heap Sort duplicate amounts passed\n";

    // Test 1: Empty vector
    vector<Transaction> empty;

    Algorithms::mergeSort(empty, SortField::ID);

    assert(empty.empty());
    assert(Algorithms::binarySearchById(empty, 1) == -1);

    cout << "Empty vector test passed\n";

    // Test 2: Single transaction
    vector<Transaction> single =
    {
        createTransaction(1, 100, "2026-11-01")
    };

    Algorithms::mergeSort(single, SortField::ID);

    assert(single.size() == 1);
    assert(single[0].transactionId == 1);
    assert(Algorithms::binarySearchById(single, 1) == 0);
    assert(Algorithms::binarySearchById(single, 2) == -1);

    cout << "Single transaction test passed\n";

    // Test 3: Merge sort by ID
    Algorithms::mergeSort(transactions, SortField::ID);

    for (size_t i = 0; i < transactions.size(); i++)
    {
        assert(
            transactions[i].transactionId ==
            static_cast<int>(i + 1)
        );
    }

    cout << "Merge sort by ID test passed\n";

    // Test 4: Binary search
    assert(Algorithms::binarySearchById(transactions, 1) == 0);
    assert(Algorithms::binarySearchById(transactions, 3) == 2);
    assert(Algorithms::binarySearchById(transactions, 5) == 4);

    cout << "Binary search test passed\n";

    // Test 5: Missing transaction
    assert(Algorithms::binarySearchById(transactions, 99) == -1);
    assert(Algorithms::binarySearchById(transactions, 0) == -1);

    cout << "Missing transaction test passed\n";

    // Test 6: Merge sort by amount
    Algorithms::mergeSort(transactions, SortField::Amount);

    for (size_t i = 1; i < transactions.size(); i++)
    {
        assert(
            transactions[i - 1].amount <=
            transactions[i].amount
        );
    }

    cout << "Merge sort by amount test passed\n";

    // Test 7: Merge sort by date
    Algorithms::mergeSort(transactions, SortField::Date);

    for (size_t i = 1; i < transactions.size(); i++)
    {
        assert(
    transactions[i - 1].transactionTimestamp <=
    transactions[i].transactionTimestamp
);
    }

    cout << "Merge sort by date test passed\n";

    // Test 8: Duplicate amounts and dates
    vector<Transaction> duplicates =
    {
        createTransaction(4, 100, "2026-11-01"),
        createTransaction(2, 100, "2026-11-01"),
        createTransaction(3, 100, "2026-11-01"),
        createTransaction(1, 100, "2026-11-01")
    };

    Algorithms::mergeSort(duplicates, SortField::Amount);

    for (size_t i = 0; i < duplicates.size(); i++)
    {
        assert(
            duplicates[i].transactionId ==
            static_cast<int>(i + 1)
        );
    }

    // Restore unsorted order before testing date ties
    duplicates =
    {
        createTransaction(4, 100, "2026-11-01"),
        createTransaction(2, 100, "2026-11-01"),
        createTransaction(3, 100, "2026-11-01"),
        createTransaction(1, 100, "2026-11-01")
    };

    Algorithms::mergeSort(duplicates, SortField::Date);

    for (size_t i = 0; i < duplicates.size(); i++)
    {
        assert(
            duplicates[i].transactionId ==
            static_cast<int>(i + 1)
        );
    }

    cout << "Duplicate values test passed\n";

    // Test 9: Even number of transactions
    vector<Transaction> even =
    {
        createTransaction(4, 400, "2026-11-04"),
        createTransaction(1, 100, "2026-11-01"),
        createTransaction(3, 300, "2026-11-03"),
        createTransaction(2, 200, "2026-11-02")
    };

    Algorithms::mergeSort(even, SortField::ID);

    for (size_t i = 0; i < even.size(); i++)
    {
        assert(
            even[i].transactionId ==
            static_cast<int>(i + 1)
        );
    }

    cout << "Even dataset test passed\n";

    // Test 10: Sort again by ID before binary search
    Algorithms::mergeSort(transactions, SortField::ID);

    assert(Algorithms::binarySearchById(transactions, 3) == 2);

    cout << "Sort and search integration test passed\n";

    cout << "\nAll algorithm tests passed!\n";

    return 0;
}