#include "Benchmark.h"
#include "Transaction.h"
#include "DoublyLinkedList.h"
#include "DataGenerator.h"
#include "Algorithms.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <numeric>
#include <iomanip>
#include <stdexcept>

using namespace std;

// Prevent search results from being optimized away
static volatile int searchResult = 0;

// Measure execution time in microseconds
template <typename Function>
double measure(Function operation)
{
    auto start = chrono::steady_clock::now();

    operation();

    auto end = chrono::steady_clock::now();

    return chrono::duration<double, micro>(
        end - start
    ).count();
}

// Save a benchmark result to CSV
static void saveResult(
    ofstream& file,
    size_t datasetSize,
    const string& structure,
    const string& operation,
    const string& testCase,
    int trial,
    double elapsed,
    const string& notes)
{
    file << datasetSize << ","
         << structure << ","
         << operation << ","
         << testCase << ","
         << trial << ","
         << fixed << setprecision(6)
         << elapsed << ","
         << notes << "\n";
}

// Display average execution time
static void printAverage(
    const string& name,
    const vector<double>& times)
{
    double total = accumulate(
        times.begin(),
        times.end(),
        0.0
    );

    double average = total / times.size();

    cout << name << ": "
         << fixed << setprecision(4)
         << average << " us\n";
}

// Load transactions into a linked list
static void loadList(
    DoublyLinkedList& list,
    const vector<Transaction>& data)
{
    for (const Transaction& transaction : data)
    {
        list.pushBack(transaction);
    }
}

void Benchmark::run()
{
    const vector<size_t> sizes =
    {
        1000,
        10000,
        100000,
        1000000
    };

    const int trials = 5;
    const int seed = 42;

    ofstream file("results/benchmark_results.csv");

    if (!file.is_open())
    {
        throw runtime_error(
            "Could not open benchmark results file."
        );
    }

    file << "dataset_size,structure,operation,"
         << "case,trial,time_us,notes\n";

    for (size_t n : sizes)
    {
        cout << "\n================================\n";
        cout << "Dataset size: " << n << "\n";
        cout << "================================\n";

        // Generate the same dataset for both structures
        vector<Transaction> data =
            generateTransactions(n, seed);

        if (data.size() != n)
        {
            throw runtime_error(
                "Incorrect generated dataset size."
            );
        }

        // Shuffle data so sorting has meaningful input
        mt19937 generator(seed);

        shuffle(
            data.begin(),
            data.end(),
            generator
        );

        // Prepare a sorted vector for binary search
        vector<Transaction> sortedData = data;

        Algorithms::mergeSort(
            sortedData,
            Algorithms::SortField::ID
        );

        // Choose the last record for linear search
        int targetId = data.back().transactionId;

        // Generated IDs are positive
        int missingId = -1;

        // Transaction used for insertion
        Transaction newTransaction = data.back();

        newTransaction.transactionId =
            static_cast<int>(n + 1);

        vector<double> listInsertTimes;
        vector<double> vectorInsertTimes;

        vector<double> listSearchTimes;
        vector<double> vectorSearchTimes;

        vector<double> listMissingTimes;
        vector<double> vectorMissingTimes;

        vector<double> listDeleteTimes;
        vector<double> vectorDeleteTimes;

        vector<double> listSortTimes;
        vector<double> vectorSortTimes;
        vector<double> quickSortTimes;
        vector<double> heapSortTimes;

        for (int trial = 1; trial <= trials; trial++)
        {
            // ===================================
            // 1. LINKED LIST INSERTION
            // ===================================

            {
                DoublyLinkedList list;

                loadList(list, data);

                double elapsed = measure([&]()
                {
                    list.pushBack(newTransaction);
                });

                listInsertTimes.push_back(elapsed);

                saveResult(
                    file, n, "linked_list",
                    "insertion", "append",
                    trial, elapsed,
                    "Append using tail pointer"
                );
            }

            // ===================================
            // 2. VECTOR INSERTION
            // ===================================

            {
                vector<Transaction> records;

                // Reserve room to measure append
                // without memory reallocation
                records.reserve(n + 1);

                records.insert(
                    records.end(),
                    data.begin(),
                    data.end()
                );

                double elapsed = measure([&]()
                {
                    records.push_back(newTransaction);
                });

                vectorInsertTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "insertion", "append",
                    trial, elapsed,
                    "Append with reserved capacity"
                );
            }

            // ===================================
            // 3. LINKED LIST LINEAR SEARCH
            // ===================================

            {
                DoublyLinkedList list;

                loadList(list, data);

                double elapsed = measure([&]()
                {
                    const Transaction* result =
                        list.findById(targetId);

                    searchResult =
                        result ? result->transactionId : -1;
                });

                if (searchResult != targetId)
                {
                    throw runtime_error(
                        "Linked list search failed."
                    );
                }

                listSearchTimes.push_back(elapsed);

                saveResult(
                    file, n, "linked_list",
                    "search", "existing_id",
                    trial, elapsed,
                    "Linear search for last record"
                );

                elapsed = measure([&]()
                {
                    const Transaction* result =
                        list.findById(missingId);

                    searchResult =
                        result ? result->transactionId : -1;
                });

                if (searchResult != -1)
                {
                    throw runtime_error(
                        "Linked list missing search failed."
                    );
                }

                listMissingTimes.push_back(elapsed);

                saveResult(
                    file, n, "linked_list",
                    "search", "missing_id",
                    trial, elapsed,
                    "Unsuccessful linear search"
                );
            }

            // ===================================
            // 4. VECTOR BINARY SEARCH
            // ===================================

            {
                double elapsed = measure([&]()
                {
                    auto index =
                        Algorithms::binarySearchById(
                            sortedData,
                            targetId
                        );

                    searchResult = index >= 0
                        ? sortedData[index].transactionId
                        : -1;
                });

                if (searchResult != targetId)
                {
                    throw runtime_error(
                        "Vector binary search failed."
                    );
                }

                vectorSearchTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "search", "existing_id",
                    trial, elapsed,
                    "Binary search on sorted vector"
                );

                elapsed = measure([&]()
                {
                    auto index =
                        Algorithms::binarySearchById(
                            sortedData,
                            missingId
                        );

                    searchResult = index >= 0
                        ? sortedData[index].transactionId
                        : -1;
                });

                if (searchResult != -1)
                {
                    throw runtime_error(
                        "Vector missing search failed."
                    );
                }

                vectorMissingTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "search", "missing_id",
                    trial, elapsed,
                    "Unsuccessful binary search"
                );
            }

            // ===================================
            // 5. LINKED LIST DELETION
            // ===================================

            {
                DoublyLinkedList list;

                loadList(list, data);

                // Delete a record from the middle
                int deleteId =
                    data[n / 2].transactionId;

                double elapsed = measure([&]()
                {
                    list.removeById(deleteId);
                });

                if (list.size() != n - 1)
                {
                    throw runtime_error(
                        "Linked list deletion failed."
                    );
                }

                listDeleteTimes.push_back(elapsed);

                saveResult(
                    file, n, "linked_list",
                    "deletion", "middle_id",
                    trial, elapsed,
                    "Search and unlink by ID"
                );
            }

            // ===================================
            // 6. VECTOR DELETION
            // ===================================

            {
                vector<Transaction> records = data;

                int deleteId =
                    data[n / 2].transactionId;

                double elapsed = measure([&]()
                {
                    for (auto it = records.begin();
                         it != records.end();
                         ++it)
                    {
                        if (it->transactionId == deleteId)
                        {
                            records.erase(it);
                            break;
                        }
                    }
                });

                if (records.size() != n - 1)
                {
                    throw runtime_error(
                        "Vector deletion failed."
                    );
                }

                vectorDeleteTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "deletion", "middle_id",
                    trial, elapsed,
                    "Linear search and erase"
                );
            }

            // ===================================
            // 7. LINKED LIST MERGE SORT
            // ===================================

            {
                DoublyLinkedList list;

                loadList(list, data);

                double elapsed = measure([&]()
                {
                    list.mergeSort();
                });

                if (list.size() != n)
                {
                    throw runtime_error(
                        "Linked list size changed after sorting."
                    );
                }

                listSortTimes.push_back(elapsed);

                saveResult(
                    file, n, "linked_list",
                    "sorting", "transaction_amount",
                    trial, elapsed,
                    "Linked list merge sort"
                );
            }

            // ===================================
            // 8. VECTOR MERGE SORT
            // ===================================

            {
                vector<Transaction> records = data;

                double elapsed = measure([&]()
                {
                    Algorithms::mergeSort(
                        records,
                        Algorithms::SortField::Amount
                    );
                });

                for (size_t i = 1;
                     i < records.size();
                     i++)
                {
                    if (records[i - 1].amount >
                        records[i].amount)
                    {
                        throw runtime_error(
                            "Vector sorting failed."
                        );
                    }
                }

                vectorSortTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "sorting", "transaction_amount",
                    trial, elapsed,
                    "Vector merge sort"
                );
            }


            // ===================================
            // 9. VECTOR QUICK SORT
            // ===================================
            {
                vector<Transaction> records = data;

                double elapsed = measure([&]()
                {
                    Algorithms::quickSort(
                        records,
                        Algorithms::SortField::Amount
                    );
                });

                // Verify ascending transaction amounts
                for (size_t i = 1; i < records.size(); ++i)
                {
                    if (records[i - 1].amount > records[i].amount)
                    {
                        throw runtime_error(
                            "Quick Sort verification failed."
                        );
                    }
                }

                quickSortTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "quick_sort", "transaction_amount",
                    trial, elapsed,
                    "Quick Sort by amount"
                );
            }


            // ===================================
            // 10. VECTOR HEAP SORT
            // ===================================
            {
                vector<Transaction> records = data;

                double elapsed = measure([&]()
                {
                    Algorithms::heapSort(
                        records,
                        Algorithms::SortField::Amount
                    );
                });

                // Verify ascending transaction amounts
                for (size_t i = 1; i < records.size(); ++i)
                {
                    if (records[i - 1].amount > records[i].amount)
                    {
                        throw runtime_error(
                            "Heap Sort verification failed."
                        );
                    }
                }

                heapSortTimes.push_back(elapsed);

                saveResult(
                    file, n, "vector",
                    "heap_sort", "transaction_amount",
                    trial, elapsed,
                    "Heap Sort by amount"
                );
            }

            cout << "Trial " << trial
                 << " completed.\n";
        }

        // Display average results

        cout << "\nData category: Generated banking transactions\n";
        cout << "Fields: transaction ID, customer ID, timestamp, amount, "
             << "merchant category, fraud status, year, month\n";
        cout << "Search field: Transaction ID\n";
        cout << "Sorting field: Transaction amount\n";
        cout << "Merchant category is stored but is not the search/sort key.\n";
        cout << "\nAverage execution times:\n\n";

        printAverage(
            "Linked list insertion [O(1), transaction record]",
            listInsertTimes
        );

        printAverage(
            "Vector insertion [O(1) amortized, transaction record]",
            vectorInsertTimes
        );

        printAverage(
            "Linked list linear search [O(n), transaction ID]",
            listSearchTimes
        );

        printAverage(
            "Vector binary search [O(log n), transaction ID]",
            vectorSearchTimes
        );

        printAverage(
            "Linked list missing search [O(n), missing ID]",
            listMissingTimes
        );

        printAverage(
            "Vector missing search [O(log n), missing ID]",
            vectorMissingTimes
        );

        printAverage(
            "Linked list deletion [O(n), transaction ID]",
            listDeleteTimes
        );

        printAverage(
            "Vector deletion [O(n), transaction ID]",
            vectorDeleteTimes
        );

        printAverage(
            "Linked list merge sort [O(n log n), amount]",
            listSortTimes
        );

        printAverage(
            "Vector merge sort [O(n log n), amount]",
            vectorSortTimes
        );

        printAverage(
            "Vector quick sort [average O(n log n), worst O(n^2), amount]",
            quickSortTimes
        );

        printAverage(
            "Vector heap sort [O(n log n), amount]",
            heapSortTimes
        );
    }

    file.close();

    cout << "\nAll benchmarks completed!\n";

    cout << "Results saved to: "
         << "results/benchmark_results.csv\n";
}