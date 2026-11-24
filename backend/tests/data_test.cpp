
#include "DataGenerator.h"
#include "DoublyLinkedList.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    // Test all four required dataset sizes
    const std::size_t sizes[] = {
        1000, 10000, 100000, 1000000
    };

    for (std::size_t size : sizes) {
        std::vector<Transaction> testData =
            generateTransactions(size, 42);

        assert(testData.size() == size);
        assert(testData.front().transactionId == 1);
        assert(testData.back().transactionId ==
               static_cast<int>(size));


        // Copy identical records into the doubly linked list
        DoublyLinkedList linkedList;

        for (const Transaction& transaction : testData) {
            linkedList.pushBack(transaction);
        }

        // Verify matching record counts
        assert(linkedList.size() == testData.size());

        // Compare first, middle, and last transactions
        const std::size_t checkIndices[] = {
            0, size / 2, size - 1
        };

        for (std::size_t index : checkIndices) {
            const Transaction& expected = testData[index];

            const Transaction* found =
                linkedList.findById(expected.transactionId);

            assert(found != nullptr);
            assert(found->transactionId == expected.transactionId);
            assert(found->customerId == expected.customerId);
            assert(found->amount == expected.amount);
            assert(found->transactionTimestamp ==
                   expected.transactionTimestamp);
            assert(found->merchantCategory ==
                   expected.merchantCategory);
            assert(found->isFraud == expected.isFraud);
            assert(found->year == expected.year);
            assert(found->month == expected.month);
        }

        std::cout << "Vector and linked-list match passed: "
                  << size << " records\n";

        std::cout << "Generated and verified "
                  << size << " transactions\n";
    }

    const std::size_t count = 1000;
    const std::uint32_t seed = 42;

    // Generate two datasets with the same seed
    std::vector<Transaction> data1 =
        generateTransactions(count, seed);

    std::vector<Transaction> data2 =
        generateTransactions(count, seed);

    // Test 1: Correct number of records
    assert(data1.size() == count);
    assert(data2.size() == count);

    std::cout << "Dataset size test passed\n";

    // Test 2: Unique transaction IDs
    for (std::size_t i = 0; i < count; i++) {
        assert(data1[i].transactionId == static_cast<int>(i + 1));
    }

    std::cout << "Unique ID test passed\n";

    // Test 3: Same seed produces identical records
    for (std::size_t i = 0; i < count; i++) {
        assert(data1[i].transactionId == data2[i].transactionId);
        assert(data1[i].customerId == data2[i].customerId);
        assert(data1[i].amount == data2[i].amount);
        assert(data1[i].transactionTimestamp ==
               data2[i].transactionTimestamp);
        assert(data1[i].merchantCategory == data2[i].merchantCategory);
        assert(data1[i].isFraud == data2[i].isFraud);
        assert(data1[i].year == data2[i].year);
        assert(data1[i].month == data2[i].month);
    }

    std::cout << "Reproducibility test passed\n";

    std::cout << "\nAll data generator tests passed!\n";

    return 0;
}
