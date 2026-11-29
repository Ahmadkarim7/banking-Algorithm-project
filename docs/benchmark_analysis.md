# Banking DSA Project — Benchmark Analysis

## 1. Purpose

This project compares the performance of a doubly linked list
and a vector when processing banking transactions.

We measured insertion, searching, deletion, and sorting using
C++ and std::chrono.

## 2. Dataset

The benchmark uses generated banking transaction records.

Each record includes:
- Transaction ID
- Customer ID
- Transaction timestamp
- Transaction amount
- Merchant category
- Fraud status
- Year and month

We tested four dataset sizes:
1,000; 10,000; 100,000; and 1,000,000 transactions.

Each operation was measured across five trials per dataset size.

## 3. Search Operations

The search target is the transaction ID, not the customer ID
or transaction amount.

Existing-ID search:
Find a transaction whose ID exists in the dataset.

Missing-ID search:
Search for an ID that does not exist in the dataset.

Doubly linked list:
Uses linear search, examining nodes until the ID is found
or the list ends.

Vector:
Uses binary search on records already sorted by transaction ID.

The benchmark measures binary search separately from the
cost of preparing the sorted vector.

## 4. Theoretical Time Complexities

| Operation | Doubly Linked List | Vector |
|---|---|---|
| Append with tail pointer / reserved capacity | O(1) | O(1) amortized |
| Search by transaction ID | O(n) | O(log n) with binary search |
| Delete by transaction ID | O(n) including search | O(n) |
| Merge Sort | O(n log n) | O(n log n) |

Additional vector sorting algorithms:

| Algorithm | Average Time | Worst-Case Time | Extra Space |
|---|---|---|---|
| Merge Sort | O(n log n) | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(n^2) | O(log n) stack in our implementation |
| Heap Sort | O(n log n) | O(n log n) | O(1) |

The sorting benchmarks compare algorithms sorting by
transaction amount in ascending order.

Binary search requires records sorted by transaction ID.

## 5. Measured Sorting Results

Average execution times in microseconds (us):

| Transactions | Linked List Merge | Vector Merge | Vector Quick | Vector Heap |
|---|---:|---:|---:|---:|
| 1,000 | 95.7418 | 253.6250 | 269.7832 | 215.6250 |
| 10,000 | 1326.0248 | 2076.8666 | 2063.2916 | 2134.6750 |
| 100,000 | 11088.9420 | 15289.7998 | 17078.6002 | 18612.9418 |
| 1,000,000 | 352529.9916 | 200747.4500 | 221909.5666 | 444785.6000 |

## 6. Measured Search Results

Average execution times in microseconds (us):

| Transactions | Linked List Existing ID | Vector Binary Existing ID |
|---|---:|---:|
| 1,000 | 3.5500 | 0.1664 |
| 10,000 | 41.3752 | 1.5420 |
| 100,000 | 416.2750 | 2.1334 |
| 1,000,000 | 4801.5000 | 2.9914 |

## 7. Findings

At 1,000,000 transactions, Vector Merge Sort was faster
than Vector Quick Sort and Vector Heap Sort in our measurements.

Binary Search was much faster than Linked List Linear Search
for the existing transaction ID in the largest dataset.

These observations are consistent with the difference between
O(log n) binary search and O(n) linear search.

However, sorting the vector before binary search has a cost.
The benchmark does not include that preparation time in the
reported binary search measurement.

The performance rankings are observations from this machine,
dataset, and implementation. They are not universal guarantees.

## 8. Benchmark Method

The program generates transaction datasets and measures
operations using std::chrono.

The sorting benchmarks use transaction amount so that the
algorithms perform the same logical sorting task.

Quick Sort and Heap Sort results are checked to confirm that
transaction amounts are in ascending order.

The complete per-trial measurements are stored in:
results/benchmark_results.csv

The original benchmark results were backed up before the
updated benchmark was executed.
