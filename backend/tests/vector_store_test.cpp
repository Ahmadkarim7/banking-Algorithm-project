#include "DataGenerator.h"
#include <string>
#include <sstream>

#include "VectorStore.h"

#include <cassert>
#include <iostream>

int main() {
    VectorStore store;

    // Create three sample transactions
    Transaction t1{};
    t1.transactionId = 1;
    t1.amount = 300.0;

    Transaction t2{};
    t2.transactionId = 2;
    t2.amount = 100.0;

    Transaction t3{};
    t3.transactionId = 3;
    t3.amount = 200.0;

    // Test 1: Empty vector
    assert(store.size() == 0);
    assert(store.findById(1) == nullptr);
    std::cout << "Empty vector test passed\n";

    // Test 2: Insertion
    store.pushBack(t1);
    store.pushBack(t2);
    store.pushBack(t3);

    assert(store.size() == 3);
    std::cout << "Insertion test passed\n";

    // Test 3: Search
    assert(store.findById(2) != nullptr);
    assert(store.findById(2)->amount == 100.0);
    assert(store.findById(99) == nullptr);
    std::cout << "Search test passed\n";

    // Test 4: Removal
    assert(store.removeById(2));
    assert(store.size() == 2);
    assert(store.findById(2) == nullptr);
    assert(!store.removeById(99));
    std::cout << "Removal test passed\n";

    // Test 5: Sorting by amount
    store.pushBack(t2);
    store.sortByAmount();

    // Capture printed transactions to verify sorting
    std::ostringstream output;
    std::streambuf* original = std::cout.rdbuf(output.rdbuf());

    store.print();

    std::cout.rdbuf(original);

    std::string result = output.str();

    std::size_t first = result.find("ID 2 |");
    std::size_t second = result.find("ID 3 |");
    std::size_t third = result.find("ID 1 |");

    assert(first != std::string::npos);
    assert(second != std::string::npos);
    assert(third != std::string::npos);
    assert(first < second && second < third);

    std::cout << "Sorting order test passed\n";


    std::cout << "\nTransactions after sorting:\n";
    store.print();


    // Test VectorStore with all four required dataset sizes
    const std::size_t sizes[] = {
        1000, 10000, 100000, 1000000
    };

    for (std::size_t count : sizes) {
        std::vector<Transaction> data =
            generateTransactions(count, 42);

        VectorStore largeStore;

        // Insert identical generated records
        for (const Transaction& transaction : data) {
            largeStore.pushBack(transaction);
        }

        assert(largeStore.size() == count);

        // Check the first, middle, and last records
        const std::size_t indices[] = {
            0, count / 2, count - 1
        };

        for (std::size_t index : indices) {
            const Transaction& expected = data[index];

            const Transaction* found =
                largeStore.findById(expected.transactionId);

            assert(found != nullptr);
            assert(found->customerId == expected.customerId);
            assert(found->amount == expected.amount);
        }

        std::cout << "VectorStore dataset test passed: " << count << " records\n";
    }

std::cout << "\nAll VectorStore tests passed!\n";
    return 0;
}
