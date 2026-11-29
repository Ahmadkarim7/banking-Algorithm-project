#include "Algorithms.h"
#include <utility> // for std::swap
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

    // Quick Sort with three-way partitioning
    static void quickSortRecursive(
        std::vector<Transaction>& transactions,
        std::size_t left,
        std::size_t right,
        SortField field)
    {
        while (right - left > 1)
        {
            Transaction pivot =
                transactions[left + (right - left) / 2];

            std::size_t smaller = left;
            std::size_t current = left;
            std::size_t greater = right;

            while (current < greater)
            {
                if (comesBefore(transactions[current], pivot, field))
                {
                    std::swap(transactions[smaller],
                              transactions[current]);
                    ++smaller;
                    ++current;
                }
                else if (comesBefore(pivot, transactions[current], field))
                {
                    --greater;
                    std::swap(transactions[current],
                              transactions[greater]);
                }
                else
                {
                    ++current;
                }
            }

            // Recurse on the smaller partition first
            if (smaller - left < right - greater)
            {
                quickSortRecursive(transactions, left, smaller, field);
                left = greater;
            }
            else
            {
                quickSortRecursive(transactions, greater, right, field);
                right = smaller;
            }
        }
    }

    void quickSort(
        std::vector<Transaction>& transactions,
        SortField field)
    {
        quickSortRecursive(
            transactions, 0, transactions.size(), field
        );
    }


    // Restore the max-heap property
    static void siftDown(
        std::vector<Transaction>& transactions,
        std::size_t heapSize,
        std::size_t root,
        SortField field)
    {
        while (root < heapSize / 2)
        {
            std::size_t largest = root;
            std::size_t left = 2 * root + 1;
            std::size_t right = left + 1;

            if (left < heapSize &&
                comesBefore(transactions[largest],
                            transactions[left], field))
            {
                largest = left;
            }

            if (right < heapSize &&
                comesBefore(transactions[largest],
                            transactions[right], field))
            {
                largest = right;
            }

            if (largest == root)
            {
                break;
            }

            std::swap(transactions[root],
                      transactions[largest]);

            root = largest;
        }
    }

    // Public Heap Sort function
    void heapSort(
        std::vector<Transaction>& transactions,
        SortField field)
    {
        std::size_t n = transactions.size();

        if (n < 2)
        {
            return;
        }

        // Build a max heap
        for (std::size_t i = n / 2; i > 0; --i)
        {
            siftDown(transactions, n, i - 1, field);
        }

        // Repeatedly move the largest item to the end
        for (std::size_t end = n; end > 1; --end)
        {
            std::swap(transactions[0],
                      transactions[end - 1]);

            siftDown(transactions, end - 1, 0, field);
        }
    }

}