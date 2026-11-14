#include "DoublyLinkedList.h"
#include <iostream>

int main() {
    DoublyLinkedList history;
    history.pushBack({1, "0001", "Deposit", 150.00, "2026-11-01", 150.00});
    history.pushBack({2, "0001", "Withdrawal", 25.00, "2026-11-02", 125.00});

    std::cout << "Simulated transactions: " << history.size() << '\n';
    history.print();

    if (const Transaction* result = history.findById(2)) {
        std::cout << "Found ID 2: " << result->type << '\n';
    }
    return 0;
}
