# Banking Transaction Management and Algorithm Performance Analysis

This project is a simulated banking application that demonstrates how different data structures and algorithms perform when managing large amounts of transaction data. We created a banking dashboard using HTML, CSS, and JavaScript and a C++ backend to store, search, sort, insert, and delete transactions. We compare a doubly linked list with a vector using datasets of 1,000, 10,000, 100,000, and 1,000,000 transactions. The goal is to compare actual execution times with theoretical time complexities and understand how choosing the right data structure and algorithm affects performance.

## Team Members

- Erick Riveracastillo
- Ahmad Karim

## Technologies and Requirements

- C++ (C++17 compiler, such as `g++` or `clang++`)
- C++ Standard Library: `std::vector` for transaction storage and `<chrono>` for measuring execution time
- [cpp-httplib](https://github.com/yhirose/cpp-httplib) v0.18.3 (included in `backend/third_party/`, MIT license) for the local web server
- HTML, CSS, and JavaScript for the banking dashboard
- Make for compiling and running the C++ program
- Git for cloning the repository
- A modern web browser for the dashboard

## How to Compile and Run

### 1. Clone the repository

```bash
git clone https://github.com/Ahmadkarim7/banking-Algorithm-project.git
cd banking-Algorithm-project
```

### 2. Compile the C++ program

From the repository root, run:

```bash
make
```

### 3. Run the backend and tests

```bash
make run
make tests
```

The backend demonstrates transaction processing, while the tests check the data structures and algorithms. If the run target requires `data/transactions.csv`, place the required dataset at that path before running it.

### 4. Run the performance benchmarks

```bash
make benchmark
```

The benchmarks compare insertion, deletion, searching, and sorting for the four dataset sizes. Each measurement is repeated five times, and the average execution time is reported in microseconds (µs). Benchmark results are saved in CSV format.

### 5. Start the banking dashboard (connected to C++)

From the repository root, run:

```bash
make serve
```

This compiles the C++ server, loads `data/transactions.csv` (about 3 seconds for 1,000,000 records) and prints:

```text
Dashboard ready: http://localhost:8080
```

Open **http://localhost:8080** in a browser. Press `Ctrl+C` in the terminal to stop the server. To use another port, run `make serve PORT=8081`.

> Opening `frontend/index.html` directly (double-click) shows the page, but it cannot reach the C++ backend. The dashboard shows a banner explaining how to start the server.

What the dashboard does through the C++ backend:

- **Banking:** enter a customer ID from the dataset (1 to 59,999) to open their checking and savings accounts. The lookup is timed with a linked-list linear search and a vector binary search. Deposits, withdrawals and transfers are validated and applied in C++ and saved to disk.
- **Search Lab:** search all transactions by ID or amount. The page shows matching records and the measured C++ time for the linked list and the sorted vector.
- **Benchmarks / Complexity Explorer:** show the recorded results from `make benchmark`.

### 6. Where banking changes are saved

The original dataset `data/transactions.csv` is **never modified**. Every deposit, withdrawal or transfer is saved in the `data/` folder:

| File | Contents |
| --- | --- |
| `banking_journal.txt` | Source of truth. One line per operation (a transfer stores both halves together). Replayed when the server starts, so balances and history survive restarts. |
| `banking_activity.csv` | Readable log: transaction ID, customer, account, action, amount and balance after. |
| `banking_transactions.csv` | New transactions in the same format as `transactions.csv`, so they appear in searches. |
| `account_balances.csv` | Snapshot of every customer's current checking and savings balances. |

Each operation is written to the journal first. If that write fails, the change is undone and nothing is saved. To start over with the default balances ($2,450.00 checking, $8,000.00 savings), stop the server and run:

```bash
make reset-data
```

### API reference

The server only listens on `127.0.0.1`, so it is reachable from your own computer only. POST requests use form fields (`application/x-www-form-urlencoded`), and amounts are in dollars, for example `12.50`.

| Method | Endpoint | Parameters |
| --- | --- | --- |
| GET | `/api/status` | — |
| GET | `/api/customers/<id>` | — |
| POST | `/api/deposit` | `customerId`, `account` (`checking`/`savings`), `amount` |
| POST | `/api/withdraw` | `customerId`, `account`, `amount` |
| POST | `/api/transfer` | `customerId`, `from`, `to`, `amount` |
| GET | `/api/search` | `mode` (`id`/`amount`), `value`, `condition` (`greater`/`exact`, amount only) |

Errors return a JSON body such as `{"error":"Insufficient funds. Checking balance is $2,450.00."}` with status 400 (invalid input), 404 (not found), 422 (insufficient funds) or 500 (could not save).

## Data Structures

| Data structure | Purpose |
| --- | --- |
| Doubly linked list | Stores transactions in nodes connected by previous and next pointers. Supports forward and backward traversal. |
| Vector (`std::vector`) | Stores transactions in a dynamic array and provides direct access by index, making binary search possible on sorted data. |

## Algorithms Implemented

| Algorithm | Data structure | Description | Time complexity |
| --- | --- | --- | --- |
| Linear Search | Doubly linked list | Checks transactions one at a time until the target ID is found. | O(n) average/worst |
| Binary Search | Vector | Repeatedly divides the search range in half to find a transaction ID. Requires data sorted by ID. | O(log n) average/worst |
| Merge Sort | Doubly linked list and vector | Divides transactions into halves, sorts them, and merges them in order. | O(n log n) |
| Quick Sort | Vector | Uses a pivot and three-way partitioning to separate smaller, equal, and greater values. | O(n log n) average; O(n²) worst |
| Heap Sort | Vector | Builds a max heap and repeatedly moves the largest element to the end of the vector. | O(n log n) worst |

### Additional Operations

| Operation | Doubly linked list | Vector |
| --- | --- | --- |
| Insert at end | O(1) | O(1) amortized |
| Delete by transaction ID | O(n) | O(n) |
| Access by index | O(n) | O(1) |

Deleting a known linked-list node takes O(1), but finding that node by ID takes O(n). Vector deletion may require shifting elements.

## Sample Input and Expected Output

The following small example illustrates how the algorithms work. It is not a required terminal input format; benchmark transactions are generated by the program.

| Transaction ID | Amount |
| ---: | ---: |
| 101 | $250.00 |
| 102 | $75.00 |
| 103 | $150.00 |

Example operations and expected logical results:

```text
Search for transaction ID 102: Found ($75.00)
Search for transaction ID 999: Not found
Sort by amount (ascending): 102, 103, 101
Delete transaction ID 102: Success
Remaining transaction count: 2
```

The binary search example assumes the vector is sorted by transaction ID before searching. Sorting by amount is a separate operation.

## Performance Results

We used the same generated transaction records for both data structures. Searching was performed by transaction ID, and all sorting benchmarks used transaction amount so that the comparison was fair. Each configuration was tested five times. Sorting preparation for binary search was not included in the reported search time.

The following measured averages are taken from our project report. All times are in microseconds (µs).

### Searching

| Transactions | Linked List Linear Search | Vector Binary Search |
|---:|---:|---:|
| 1,000 | 3.2998 | 0.1836 |
| 10,000 | 31.3332 | 1.7000 |
| 100,000 | 396.5252 | 4.0000 |
| 1,000,000 | 4548.0500 | 3.9500 |

### Sorting

| Transactions | Linked List Merge Sort | Vector Merge Sort | Quick Sort | Heap Sort |
|---:|---:|---:|---:|---:|
| 1,000 | 47.1336 | 121.7500 | 117.2168 | 125.5250 |
| 10,000 | 925.4250 | 1457.1334 | 1484.7416 | 1572.8748 |
| 100,000 | 11343.0664 | 15523.5498 | 16820.4916 | 18273.8168 |
| 1,000,000 | 347564.6080 | 202451.4582 | 220798.9916 | 412211.2750 |

### Insertion and Deletion

| Transactions | Linked List Insertion | Vector Insertion | Linked List Deletion | Vector Deletion |
|---:|---:|---:|---:|---:|
| 1,000 | 0.0248 | 0.0082 | 1.5500 | 1.8166 |
| 10,000 | 0.0334 | 0.1084 | 15.5168 | 23.5332 |
| 100,000 | 0.0916 | 0.0584 | 239.9332 | 175.9916 |
| 1,000,000 | 0.0250 | 0.0916 | 2311.5168 | 2030.1002 |

The results show that binary search is much faster than linear search on large datasets when the vector is already sorted. Linked-list merge sort performed better on smaller datasets, but vector merge sort was the fastest sorting algorithm at one million transactions. Insertion times remained relatively low for both structures. These results demonstrate that algorithms with similar theoretical time complexities can have different actual execution times due to factors such as memory layout and caching.

## Project Structure

```text
banking-Algorithm-project/
├── backend/
│   ├── include/ src/ tests/  # Data structures, algorithms, banking logic, tests
│   ├── server/               # Web server: BankingApp + HTTP API (server.cpp)
│   └── third_party/          # cpp-httplib (single-header HTTP library, MIT license)
├── frontend/                 # Dashboard; js/api.js calls the C++ server
├── data/                     # transactions.csv + saved banking activity
├── docs/                     # Project documentation and report
├── results/                  # Benchmark results and analysis
├── Makefile                  # Build and run commands
├── TASKS_AND_PROGRESS.md     # Development plan
└── README.md
```

## Limitations

- The project uses simulated transactions rather than real customer information.
- The server keeps all 1,000,000 transactions in a linked list and three sorted vectors (about 650 MB of memory) so the structures can be compared live.
- Linked-list timings in the dashboard average fewer runs (at least 3) when one search takes longer than about 250 ms, so the page stays responsive. `make benchmark` gives the full five-trial measurements.
- Binary search requires sorted data; its measured runtime does not include sorting preparation.
- The application is intended for educational purposes and does not include production banking security, authentication, or database management.

## Project Report

[Final Project Report](docs/Project_Report.pdf)

The report contains the project objectives, system architecture, algorithm pseudocode, time complexity analysis, experimental results, challenges, and team reflections.

## Algorithm Performance Results

We tested our sorting and searching algorithms using 1,000,000 simulated banking transactions. The chart below compares their average execution times in microseconds (us).

![Banking DSA Performance Charts](results/Banking_DSA_Charts.png)

For detailed benchmark results and time-complexity explanations, see [Performance Analysis](results/analysis.md).
