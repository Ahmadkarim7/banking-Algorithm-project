
#include "DoublyLinkedList.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// Capture printed output so we can check its order
std::string capturePrint(const DoublyLinkedList& list, bool reverse) {
    std::ostringstream output;
    std::streambuf* oldBuffer = std::cout.rdbuf(output.rdbuf());

    if (reverse) {
        list.printReverse();
    } else {
        list.print();
    }

    std::cout.rdbuf(oldBuffer);
    return output.str();
}

int main() {
    DoublyLinkedList list;

    // Test 1: Empty list
    assert(list.size() == 0);
    assert(list.findById(10) == nullptr);
    assert(!list.removeById(10));

    // These transactions use the default Transaction constructor.
    // Set the fields needed for our linked list tests.
    Transaction t1{};
    t1.transactionId = 1;
    t1.merchantCategory = "Food";
    t1.amount = 300;

    Transaction t2{};
    t2.transactionId = 2;
    t2.merchantCategory = "Shopping";
    t2.amount = 100;

    Transaction t3{};
    t3.transactionId = 3;
    t3.merchantCategory = "Travel";
    t3.amount = 200;

    // Test 2: Insertion
    list.pushBack(t1);
    list.pushBack(t2);
    list.pushBack(t3);

    assert(list.size() == 3);
    std::cout << "Insertion test passed\n";

    // Test 3: Search
    assert(list.findById(2) != nullptr);
    assert(list.findById(2)->amount == 100);
    assert(list.findById(99) == nullptr);
    std::cout << "Search test passed\n";

    // Test 4: Reverse traversal
    std::string reverse = capturePrint(list, true);

    assert(reverse.find("ID 3") < reverse.find("ID 2"));
    assert(reverse.find("ID 2") < reverse.find("ID 1"));
    std::cout << "Reverse traversal test passed\n";

    // Test 5: Merge sort (ascending amount)
    list.mergeSort();

    std::string sorted = capturePrint(list, false);

    assert(sorted.find("ID 2") < sorted.find("ID 3"));
    assert(sorted.find("ID 3") < sorted.find("ID 1"));
    std::cout << "Merge sort test passed\n";

    // Test 6: Reverse traversal after sorting
    reverse = capturePrint(list, true);

    assert(reverse.find("ID 1") < reverse.find("ID 3"));
    assert(reverse.find("ID 3") < reverse.find("ID 2"));
    std::cout << "Reverse after sorting test passed\n";

    // Test 7: Remove first, middle, and last nodes
    assert(list.removeById(2));
    assert(list.size() == 2);
    assert(list.findById(2) == nullptr);

    assert(list.removeById(3));
    assert(list.size() == 1);

    assert(list.removeById(1));
    assert(list.size() == 0);

    assert(!list.removeById(99));
    std::cout << "Removal test passed\n";

    // Test 8: Clear
    list.pushBack(t1);
    list.clear();

    assert(list.size() == 0);
    assert(list.findById(1) == nullptr);
    std::cout << "Clear test passed\n";

    // Test 9: Benchmark
    list.pushBack(t1);
    list.pushBack(t2);
    list.pushBack(t3);

    std::cout << "\nBenchmark results:\n";
    list.benchmarkOperations();

    std::cout << "\nAll Doubly Linked List tests passed!\n";
    return 0;
}
