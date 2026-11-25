#include "Algorithms.h"

namespace Algorithms
{
    // Compare two transactions
    static bool comesBefore(
        const Transaction& a,
        const Transaction& b,
        SortField field)
    {
        switch (field)
        {
            case SortField::ID:
                return a.transactionId < b.transactionId;

            case SortField::Amount:
                if (a.amount != b.amount)
                {
                    return a.amount < b.amount;
                }
                break;

            case SortField::Date:
            if (a.transactionTimestamp != b.transactionTimestamp)
    {
             return a.transactionTimestamp < b.transactionTimestamp;
    }
            break;
        }

        // Use ID when amounts or dates are equal
        return a.transactionId < b.transactionId;
    }

    // Binary Search
    std::ptrdiff_t binarySearchById(
        const std::vector<Transaction>& transactions,
        int targetId)
    {
        std::size_t left = 0;
        std::size_t right = transactions.size();

        while (left < right)
        {
            std::size_t mid = left + (right - left) / 2;

            if (transactions[mid].transactionId == targetId)
            {
                return static_cast<std::ptrdiff_t>(mid);
            }
            else if (transactions[mid].transactionId < targetId)
            {
                left = mid + 1;
            }
            else
            {
                right = mid;
            }
        }

        return -1;
    }

    // Merge two sorted parts
    static void merge(
        std::vector<Transaction>& transactions,
        std::vector<Transaction>& temp,
        std::size_t left,
        std::size_t mid,
        std::size_t right,
        SortField field)
    {
        std::size_t i = left;
        std::size_t j = mid;
        std::size_t k = left;

        while (i < mid && j < right)
        {
            if (!comesBefore(
                    transactions[j],
                    transactions[i],
                    field))
            {
                temp[k] = transactions[i];
                i++;
            }
            else
            {
                temp[k] = transactions[j];
                j++;
            }

            k++;
        }

        // Copy remaining elements from left part
        while (i < mid)
        {
            temp[k] = transactions[i];
            i++;
            k++;
        }

        // Copy remaining elements from right part
        while (j < right)
        {
            temp[k] = transactions[j];
            j++;
            k++;
        }

        // Copy sorted elements back
        for (std::size_t index = left;
             index < right;
             index++)
        {
            transactions[index] = temp[index];
        }
    }

    // Recursive merge sort
    static void mergeSortRecursive(
        std::vector<Transaction>& transactions,
        std::vector<Transaction>& temp,
        std::size_t left,
        std::size_t right,
        SortField field)
    {
        // Base case
        if (right - left <= 1)
        {
            return;
        }

        std::size_t mid = left + (right - left) / 2;

        // Sort left half
        mergeSortRecursive(
            transactions, temp, left, mid, field
        );

        // Sort right half
        mergeSortRecursive(
            transactions, temp, mid, right, field
        );

        // Merge both halves
        merge(transactions, temp, left, mid, right, field);
    }

    // Public merge sort function
    void mergeSort(
        std::vector<Transaction>& transactions,
        SortField field)
    {
        if (transactions.size() <= 1)
        {
            return;
        }

        std::vector<Transaction> temp = transactions;

        mergeSortRecursive(
            transactions,
            temp,
            0,
            transactions.size(),
            field
        );
    }
}