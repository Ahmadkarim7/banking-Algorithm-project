#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <cstddef>
#include "Transaction.h"

namespace Algorithms
{
    enum class SortField
    {
        ID,
        Amount,
        Date
    };

    // Binary search on a vector sorted by ID
    std::ptrdiff_t binarySearchById(
        const std::vector<Transaction>& transactions,
        int targetId
    );

    // Merge sort by ID, amount or date
    void mergeSort(
        std::vector<Transaction>& transactions,
        SortField field = SortField::ID
    );
}

#endif