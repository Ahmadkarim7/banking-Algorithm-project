#pragma once

#include "BankAccount.h"
#include <stdexcept>
#include <string>

struct CustomerAccount {
    int customerId;
    BankAccount checking;
    BankAccount savings;

    CustomerAccount(
        int id,
        long long checkingBalance = 245000,
        long long savingsBalance = 800000
    )
        : customerId(id),
          checking("CHK-" + std::to_string(id), checkingBalance),
          savings("SAV-" + std::to_string(id), savingsBalance)
    {
        if (id <= 0) {
            throw std::invalid_argument("Invalid customer ID");
        }
    }
};
