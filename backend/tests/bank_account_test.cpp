
#include "BankAccount.h"
#include <iostream>
#include <cassert>

int main() {
    BankAccount checking("ACC001", 50000);
    BankAccount savings("ACC002", 100000);

    // Test deposit
    assert(checking.deposit(10000));
    assert(checking.getBalance() == 60000);

    // Test withdrawal
    assert(checking.withdraw(3000));
    assert(checking.getBalance() == 57000);

    // Test insufficient funds
    assert(!checking.withdraw(70000));
    assert(checking.getBalance() == 57000);

    // Test invalid amount
    assert(!checking.deposit(-100));
    assert(!checking.withdraw(0));

    // Test transfer
    assert(checking.transferTo(savings, 20000));
    assert(checking.getBalance() == 37000);
    assert(savings.getBalance() == 120000);

    // Test invalid transfer
    assert(!checking.transferTo(checking, 1000));
    assert(!checking.transferTo(savings, 50000));

    std::cout << "All BankAccount tests passed!\n";

    std::cout << "Checking: $"
              << checking.getBalance() / 100.0 << "\n";

    std::cout << "Savings: $"
              << savings.getBalance() / 100.0 << "\n";

    return 0;
}
