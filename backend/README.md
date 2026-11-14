# C++ backend / DSA experiments

This folder is a **standalone C++ program**, not yet a web server or API.

## Current starter

- `Transaction.h`: record format
- `DoublyLinkedList.h/.cpp`: append, linear search, printing, cleanup
- `main.cpp`: two example transactions
- `CMakeLists.txt`: build setup

## To implement together

1. Vector-based transaction storage
2. Deletion and insertion tests in each structure
3. Binary search on a sorted vector
4. Merge sort (choose ID, amount, or date as a sorting key)
5. Generated **simulated** transaction datasets of 1k, 10k, 100k, 1M
6. `std::chrono` measurements and repeated-run summaries
7. Export timing results for comparison in reports and charts
8. Define an integration approach before connecting the frontend to C++

Document whether timings include search/traversal cost, since list deletion only becomes constant-time **after the node is located**.
