# Banking Application UI + DSA Performance Project

**CSCI 374 | Shared implementation plan and progress tracker**  
**Team:** Erick Riveracastillo and Ahmad Karim  
**Technologies from the proposal:** HTML, CSS, JavaScript (frontend); C++ (transactions, data structures, algorithms, timing).  
**Project goal:** A simulated banking dashboard plus measurements of linked list vs. vector operations on 1,000, 10,000, 100,000, and 1,000,000 records.

> **Read first:** This plan contains **Task 0 (the ZIP starter already created)** and **Tasks 1–8 (the work to finish)**. The pseudocode describes what to write; it is intentionally not a copy/paste finished solution. Implement, explain, and test each part together. Some suggested design details (buttons, API, file names, test methods) extend the proposal to turn it into a buildable project; the core requirements come from your proposal.

## What you have now (from the original starter ZIP)

```text
banking-Algorithm-project/              # Your local GitHub repository name can differ
├── README.md
├── .gitignore
├── TASKS_AND_PROGRESS.md                # This new guide: put it here
├── frontend/
│   ├── index.html                      # Starter dashboard
│   ├── css/style.css                   # Starter styling
│   ├── js/app.js                       # Sample transaction display only
│   └── assets/
├── backend/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── include/
│   │   ├── Transaction.h              # Existing Transaction struct
│   │   └── DoublyLinkedList.h          # Existing list interface
│   ├── src/
│   │   ├── main.cpp                    # Tiny demo
│   │   └── DoublyLinkedList.cpp        # Some methods implemented
│   └── tests/                          # Place tests here
├── docs/roadmap.md
└── results/                            # Place benchmark CSV and analysis here
```

**What already exists in the starter:** `Transaction` has ID, account number, type, amount, date, and balance. `DoublyLinkedList` has `pushBack`, `findById`, `size`, `print`, `clear`, and destructor. The sample UI displays balances and a hard-coded transaction history. **Not yet done:** reverse traversal, deletion, vector comparison, data generator, merge sort, binary search, benchmarks, deposit/withdraw/transfer behavior, and frontend↔C++ connection.

---

## Task 0 — Download, inspect, run, and share the starter project

**Purpose:** Use the ZIP that was already created. Don't rebuild the same folders or assume the starter is complete.

**Steps**
1. Extract `banking-dsa-project.zip`. Move its *contents* into your existing `banking-Algorithm-project` folder if that is your chosen repository. Do **not** create a second Git repository inside it.
2. Open the repository folder in VS Code. Confirm `frontend/`, `backend/`, `docs/`, `results/`, `README.md`, and `.gitignore` are present.
3. Place this `TASKS_AND_PROGRESS.md` at the repository root.
4. Open the starter frontend: `open frontend/index.html` (run from the repository root on macOS).
5. Test the existing C++ demo:

   ```bash
   g++ -std=c++17 -I backend/include backend/src/main.cpp backend/src/DoublyLinkedList.cpp -o banking-demo
   ./banking-demo
   ```

6. Check `git status`. If you have not committed the initial files, make an initial commit. Connect the existing repository to GitHub and invite your teammate as a collaborator. Confirm both teammates can clone/pull. Delete or ignore the locally compiled `banking-demo` executable; do not commit it.
7. Add a **real** Task 0 entry in the commit log after you do the steps. Do not invent dates, times, or commit hashes.

**Pseudocode**
```text
OPEN project
CHECK required folders and files
RUN frontend in browser
COMPILE C++ starter
RUN C++ demo; confirm 2 records and successful ID search
COMMIT source files; PUSH to GitHub
INVITE teammate; teammate CLONES and RUNS project
```

**Done when:** Both people have access and can run the separate starter programs. **Status:** Starter ZIP created; local/GitHub setup and teammate access must be verified.

---

## Task 1 — Design the transaction model and basic banking rules

**Purpose:** Agree on the data fields before writing more code.

**Files:** `backend/include/Transaction.h`; suggested `backend/include/BankAccount.h`, `backend/src/BankAccount.cpp`; `docs/roadmap.md`.

**Steps**
1. Review the existing `Transaction` fields: `transactionId`, `accountNumber`, `type`, `amount`, `date`, `balance`.
2. Decide consistent types/meaning: unique integer transaction ID; account number as text; type as Deposit/Withdrawal/Transfer; date as `YYYY-MM-DD`; `balance` as the account's balance *after* the transaction.
3. For real balance math in the demo, prefer **integer cents** (e.g. `balanceCents`) to avoid floating-point money errors. You may keep the starter `double` during initial testing, then convert consistently before implementing banking actions. Document the decision.
4. Create a small demo account model with account number and balance; use simulated data only. No real credentials, customers, or money transfers.
5. Define rules: positive amounts only; withdrawal/transfer cannot exceed available balance; transfers between two distinct demo accounts; ID increments without reuse.
6. Manually construct 2–3 transactions and print all six required transaction fields.

**Pseudocode**
```text
DEFINE Transaction:
    id, accountNumber, type, amount, date, balanceAfter

DEFINE Account:
    accountNumber, balance

FUNCTION makeTransaction(id, account, type, amount, date):
    REQUIRE amount > 0
    SET account balance according to type and banking rules
    RETURN Transaction(id, account number, type, amount, date, new balance)
```

**Test:** Deposit $100 increases a sample balance by $100; withdrawal $30 decreases it by $30; withdrawal larger than balance is rejected; IDs are unique.

**Done when:** Transaction records are understandable, consistent, and ready for both the UI and DSA tests.

---

## Task 2 — Complete the HTML/CSS/JavaScript banking dashboard

**Purpose:** Make a simple, readable bank-style UI before connecting it to C++.

**Files:** `frontend/index.html`, `frontend/css/style.css`, `frontend/js/app.js`.

**HTML — what to create**
1. Page header: banking app title and a visible **Simulated data / Class project** label.
2. Account cards: Checking and Savings, account number (masked/demo) and current balance.
3. Action area: Deposit, Withdraw, Transfer buttons, plus an amount field and account selection. For a transfer, choose source and destination accounts.
4. Transaction history: a table/list with transaction ID, date, account, type, amount, and balance after transaction. Add forward/back navigation or newest/oldest view.
5. Feedback area: show messages such as "Deposit successful" or "Insufficient funds"; add a loading/error state for later API integration.

**CSS — how it should look**
1. Use a clear header, two account cards, one action panel, and one transaction history section.
2. Use CSS Grid/Flexbox; make mobile/small-window layout stack vertically.
3. Make amounts easy to read; align table columns; use readable fonts and contrast.
4. Show clear disabled/error states; don't rely on color alone for meaning.

**JavaScript — implementation steps**
1. Store **temporary sample accounts and transactions** in arrays/objects (only for this phase).
2. Write functions to render balances and render the transaction table.
3. Read button clicks and form inputs, validate amount/account, and update demo state.
4. Render the updated balance and history after each successful action; show helpful error messages for invalid requests.
5. Keep data/state functions separate from DOM-rendering functions so Task 7 can replace temporary sample state with C++ backend responses.

**Pseudocode**
```text
accounts = [{number: "0001", balance: ...}, {number: "0002", balance: ...}]
transactions = []

FUNCTION renderAccounts():
    FOR EACH account: find its HTML balance element and display money

FUNCTION renderTransactions():
    CLEAR transaction table
    FOR EACH transaction in display order:
        CREATE row with id/date/account/type/amount/balance
        ADD row to table

FUNCTION handleAction(action, amount, fromAccount, toAccount):
    IF amount is missing or <= 0: SHOW "Enter a positive amount"; STOP
    IF account choice invalid: SHOW error; STOP
    IF withdraw/transfer and balance too small: SHOW error; STOP
    UPDATE temporary account(s)
    ADD demo transaction record(s)
    CALL renderAccounts()
    CALL renderTransactions()
    SHOW success message

ON PAGE LOAD: renderAccounts(); renderTransactions()
ON BUTTON CLICK: read inputs; handleAction(...)
```

**Test:** Displays both accounts; valid deposit, withdraw, transfer work with sample data; invalid/negative amounts are rejected; history updates; mobile layout is usable.

**Done when:** UI works locally with temporary JavaScript data. **Not yet connected to C++.**

---

## Task 3 — Finish the C++ doubly linked list from scratch

**Purpose:** Implement a true doubly linked list: each node stores a transaction and links in both directions.

**Files:** `backend/include/DoublyLinkedList.h`, `backend/src/DoublyLinkedList.cpp`, `backend/tests/linked_list_test.cpp` (new).

**Data members and interface (suggested)**
```text
CLASS DoublyLinkedList:
  PRIVATE Node:
      Transaction data
      Node* prev
      Node* next

  PRIVATE head = nullptr, tail = nullptr, count = 0

  PUBLIC:
      pushBack(Transaction t)       // add at end
      pushFront(Transaction t)      // optional useful practice
      findById(int id)              // return pointer to data or not found
      removeById(int id) -> bool    // delete matching node
      printForward()                // head -> next
      printBackward()               // tail -> prev
      size() -> integer
      empty() -> bool
      clear()                       // delete every node
      destructor                     // call clear()
```

**Already in starter:** `pushBack`, `findById`, `size`, `print` (forward only), `clear`, and destructor. Read and understand these; extend them rather than duplicating functions. In C++ you can keep `print()` and add `printBackward()` instead of renaming it.

**Function-by-function pseudocode**

**A. `pushBack(t)` — add one transaction at the end**
```text
newNode = new Node(t)
newNode.prev = tail
newNode.next = null
IF list is empty: head = newNode
ELSE: tail.next = newNode
tail = newNode
count = count + 1
```

**B. `pushFront(t)` (optional) — add at beginning**
```text
newNode = new Node(t)
newNode.prev = null
newNode.next = head
IF list is empty: tail = newNode
ELSE: head.prev = newNode
head = newNode
count = count + 1
```

**C. `findById(id)` — linear search, O(n)**
```text
current = head
WHILE current is not null:
    IF current.data.transactionId == id: RETURN address of current.data
    current = current.next
RETURN null
```

**D. `removeById(id)` — locate, reconnect, delete**
```text
current = head
WHILE current is not null AND current.data.id != id:
    current = current.next
IF current is null: RETURN false
IF current.prev is not null: current.prev.next = current.next
ELSE: head = current.next              // removed first node
IF current.next is not null: current.next.prev = current.prev
ELSE: tail = current.prev              // removed last node
DELETE current
count = count - 1
RETURN true
```

**E. `printForward()` and `printBackward()`**
```text
FORWARD:  current = head; WHILE current != null: PRINT data; current = current.next
BACKWARD: current = tail; WHILE current != null: PRINT data; current = current.prev
```

**F. `clear()` and destructor**
```text
current = head
WHILE current != null:
    nextNode = current.next
    DELETE current
    current = nextNode
head = null; tail = null; count = 0
DESTRUCTOR: CALL clear()
```

**Important linked-list rules**
- Empty list: `head == nullptr`, `tail == nullptr`, `count == 0`.
- Nonempty list: `head->prev == nullptr` and `tail->next == nullptr`.
- For neighboring nodes: `node->next->prev == node` and `node->prev->next == node` where links exist.
- In the starter, copying is disabled because copying raw node pointers would cause ownership problems. Keep that protection unless you intentionally implement a deep copy.

**Tests (write assertions):** Empty list; insert 1; insert 3; forward/backward order; find first/middle/last/missing ID; remove head/tail/middle/only node; remove missing ID; clear twice; verify size and links after each operation.

**Complexity notes:** Append with a tail pointer O(1); search O(n); `removeById` O(n) overall because it first searches; unlinking a **known node** O(1); traversal O(n).

**Done when:** All required operations work without crashes, leaks, or broken pointers.

---

## Task 4 — Add `std::vector` and generate datasets

**Purpose:** Compare the same transaction records stored two ways.

**Suggested files:** `backend/include/DataGenerator.h`, `backend/src/DataGenerator.cpp`, `backend/include/VectorStore.h`, `backend/src/VectorStore.cpp` (or keep simple free functions), `backend/tests/data_test.cpp`.

**Steps**
1. Define `std::vector<Transaction>` as the second storage choice. Keep a similar interface: append, search, remove, print, sort.
2. Write a deterministic generator with a fixed random seed so tests can be repeated.
3. Generate transaction IDs `1...N` and simulated account numbers, types, amounts, dates, and balances.
4. Create **one** dataset of size `N`, then load **the same records** into the linked list and vector.
5. Test sizes **1,000; 10,000; 100,000; 1,000,000**. Avoid printing a million records to the terminal.
6. Check size, unique IDs, and a few known records before benchmarking.

**Pseudocode**
```text
FUNCTION generateTransactions(N, seed):
    START seeded random generator
    data = empty vector
    FOR id = 1 TO N:
        SELECT simulated account, type, positive amount, date
        CALCULATE/ASSIGN consistent simulated balance
        APPEND Transaction(id, account, type, amount, date, balance) TO data
    RETURN data

FUNCTION loadSameData(data):
    list = empty DoublyLinkedList
    vector = empty std::vector<Transaction>
    FOR EACH t IN data:
        list.pushBack(t)
        vector.push_back(t)
    ASSERT list.size == vector.size == data.size
```

**Vector operation ideas**
```text
append: vector.push_back(t)
removeById: scan to matching index; vector.erase(index)
traverse: FOR EACH transaction IN vector: PRINT/READ transaction
```

**Test:** Every requested size loads; both structures have matching record counts and IDs; memory use is reasonable.

**Done when:** Reproducible datasets are available for both structures.

---

## Task 5 — Write search and merge sort algorithms

**Purpose:** Compare linear search on the linked list with binary search on a **sorted** vector, and sort transactions by ID, amount, or date.

**Suggested files:** `backend/include/Algorithms.h`, `backend/src/Algorithms.cpp`, `backend/tests/algorithms_test.cpp` (linked-list merge sort may live in its list class).

### A. Linked-list linear search — O(n)
Use the `findById()` written in Task 3. Walk one node at a time from `head` until ID is found or the end is reached.

### B. Vector binary search — O(log n) **after vector is sorted by ID**
```text
FUNCTION binarySearchById(sortedVector, targetId):
    left = 0
    right = sortedVector.size - 1
    WHILE left <= right:
        middle = left + (right - left) / 2
        IF sortedVector[middle].id == targetId: RETURN middle
        IF sortedVector[middle].id < targetId: left = middle + 1
        ELSE: right = middle - 1
    RETURN NOT_FOUND
```

### C. Merge sort for vector — O(n log n)
```text
FUNCTION mergeSort(vector, left, right, field):
    IF left >= right: RETURN
    mid = left + (right - left) / 2
    mergeSort(vector, left, mid, field)
    mergeSort(vector, mid + 1, right, field)
    MERGE the two sorted parts using the selected field

FUNCTION merge(leftPart, rightPart, field):
    COMPARE front elements by chosen field (ID, amount, or date)
    MOVE the smaller item into output
    WHEN one part is empty, APPEND the rest
```

### D. Merge sort for the **doubly linked list** — recommended to demonstrate DSA
```text
FUNCTION sortLinkedList(head, field):
    IF head is null OR head.next is null: RETURN head
    FIND middle using slow and fast pointers
    SPLIT list into two halves; disconnect their next/prev links
    left  = sortLinkedList(firstHalf, field)
    right = sortLinkedList(secondHalf, field)
    RETURN mergeSortedNodes(left, right, field)

FUNCTION mergeSortedNodes(left, right, field):
    REPEATEDLY choose the smaller current node
    CONNECT chosen node using BOTH next and prev pointers
    RETURN new head
AFTER SORT: update list.head, list.tail and boundary links; keep count unchanged
```

**Comparator**
```text
comesBefore(a, b, field):
    IF field == "id":     compare a.transactionId and b.transactionId
    IF field == "amount": compare a.amount and b.amount
    IF field == "date":   compare YYYY-MM-DD strings
    IF equal:             use transactionId as a consistent tie-breaker
```

**Important fairness rule:** Binary search by ID is valid only on data **sorted by ID**. If you sort by amount/date, sort by ID again before binary searching. Record sorting cost separately from search cost; don't hide it.

**Tests:** Found/missing IDs, first/last IDs, empty and 1-element collections, even/odd sizes, duplicate amounts/dates, sorted ascending by all 3 fields, forward/backward list links still correct after sort.

**Done when:** All algorithms produce correct results on small hand-checkable inputs.

---

## Task 6 — Measure performance using C++ `<chrono>`

**Purpose:** Compare actual running times with theoretical complexity.

**Suggested files:** `backend/src/Benchmark.cpp`, `backend/include/Benchmark.h`, `results/benchmark_results.csv`, `results/analysis.md`.

**Steps**
1. Use `std::chrono::steady_clock` to time each operation, preferably in microseconds (`us`) or milliseconds (`ms`); always label units.
2. For each dataset size `N = 1000, 10000, 100000, 1000000`, generate one dataset and create both structures from it.
3. Measure **search**, **insertion**, **deletion**, and **sorting** on each relevant structure. Measure both successful and unsuccessful searches if useful.
4. For reliable comparisons, reset or rebuild fresh data before every insertion/deletion/sort test. Do not accidentally benchmark changing sizes.
5. Repeat each test several times (e.g. 5–10); report median or average. Avoid printing to console **inside** timed operations.
6. Include the search for a node/index when you report deletion "by ID" time; optionally measure *unlink known node* separately and label that distinction.
7. Save results to a CSV and explain which operations appear close to O(1), O(log n), O(n), or O(n log n).

**Timing pseudocode**
```text
FUNCTION measure(operation):
    start = steady_clock.now()
    RUN operation
    end = steady_clock.now()
    RETURN elapsed time in microseconds

FOR EACH N IN [1000, 10000, 100000, 1000000]:
    baseData = generateTransactions(N, fixedSeed)
    FOR EACH operation AND data structure:
        REPEAT several times:
            REBUILD fresh input from baseData when needed
            elapsed = measure(operation only)
            SAVE elapsed
        CALCULATE summary time
        APPEND result row to CSV
```

**CSV header**
```csv
dataset_size,structure,operation,case,trial,time_us,notes
```

**Example row FORMAT ONLY (not a measured result):**
```csv
1000,linked_list,search,existing_id,1,REPLACE_WITH_REAL_TIME,linear search
```

**Analysis prompts:** Does binary search grow slowly for increasing N? Why can appending with a tail pointer be O(1)? Why is removing by ID still O(n)? Does the sorted vector need setup time? How does merge sort grow for large inputs?

**Done when:** You have **real, repeatable** measurements for the required sizes (or explicitly document hardware/memory limitations), a CSV, and written explanations.

---

## Task 7 — Make frontend actions use the C++ backend

**Purpose:** Connect the dashboard to C++ instead of leaving sample values only in JavaScript.

**Important:** A normal browser **cannot call a compiled C++ executable directly**. Choose a small local **HTTP API** in C++ (with a suitable HTTP/JSON library) and use JavaScript `fetch()`. This is a suggested implementation choice; the proposal requires C++ logic and the frontend but does not specify an API framework. Keep your DSA implementation in C++.

**Suggested files:** `backend/src/server.cpp`, `backend/include/BankingService.h`, `backend/src/BankingService.cpp`, `frontend/js/api.js`. You may need a small HTTP and JSON library (record dependencies in the README).

**Steps**
1. Create a C++ `BankingService` holding demo accounts, next transaction ID, and a linked-list transaction history.
2. Write C++ methods `getAccounts()`, `getTransactions(account)`, `deposit(account, amount)`, `withdraw(account, amount)`, `transfer(from, to, amount)`.
3. Each valid operation checks inputs, updates balance(s), adds transaction record(s), and returns updated state. A transfer should debit one account and credit the other; record both sides or clearly document one transfer representation.
4. Expose local endpoints such as `GET /api/accounts`, `GET /api/transactions`, `POST /api/deposit`, `POST /api/withdraw`, `POST /api/transfer`.
5. In `frontend/js/api.js`, call the API with `fetch()`; parse JSON; handle failed requests.
6. Change `app.js` to render responses from C++ rather than changing hard-coded arrays. After a successful action, refetch account balances and transaction history.
7. Test with fake accounts only. Use `localhost` for class demonstrations; this is **not** a production-grade banking application.

**C++ service pseudocode**
```text
FUNCTION deposit(accountId, amount):
    IF account does not exist OR amount <= 0: RETURN error
    account.balance += amount
    transaction = new Transaction(nextId++, accountId, "Deposit", amount, date, account.balance)
    history.pushBack(transaction)
    RETURN success + updated account

FUNCTION withdraw(accountId, amount):
    IF invalid amount/account: RETURN error
    IF account.balance < amount: RETURN "Insufficient funds"
    account.balance -= amount
    history.pushBack(new withdrawal transaction)
    RETURN success + updated account

FUNCTION transfer(fromId, toId, amount):
    VALIDATE accounts exist, are different, amount > 0, sufficient funds
    DEBIT from account; CREDIT to account
    RECORD matching transaction(s) with updated balances
    RETURN success + new balances
```

**JavaScript pseudocode**
```text
FUNCTION loadDashboard():
    accounts = AWAIT fetch("/api/accounts")
    transactions = AWAIT fetch("/api/transactions")
    RENDER both

FUNCTION submitDeposit(form):
    VALIDATE form
    response = AWAIT fetch("/api/deposit", POST JSON form data)
    IF response failed: SHOW error; RETURN
    AWAIT loadDashboard()
    SHOW success
```

**Tests:** Deposit, withdrawal, transfer reflect in frontend balance and history; invalid requests are rejected; front/back run together following documented commands. Use one consistent local server address/port and configure local development routing/CORS if the UI is served separately.

**Done when:** Banking operations visibly change C++-managed state, not just browser sample arrays.

---

## Task 8 — Final tests, results explanation, README, and demonstration

**Purpose:** Show the full project satisfies your proposal and that both teammates understand it.

**Steps**
1. Run linked-list, vector, search, sort, and banking rule tests; fix failures.
2. On a fresh clone, follow your README to build C++, start the local backend, and open the frontend successfully.
3. Save `results/benchmark_results.csv` and explain results in `results/analysis.md`; compare actual measurements with O(1), O(log n), O(n), O(n log n). Do not claim a time complexity solely from one timing.
4. Prepare a demo: show checking/savings balances; deposit; withdraw; transfer; transaction history; forward/back list traversal; search; sort; and timed datasets.
5. Be ready to explain `head`, `tail`, `prev`, `next`, `pushBack`, `removeById`, destructor/`clear`, vector, binary search, merge sort, and chrono.
6. Ensure the repository excludes compiled executables, build output, secrets, and giant generated datasets. Commit small data samples or benchmark summaries only.
7. Update the progress table below with actual owner, dates, and the commit that completed each task.

**Final verification pseudocode**
```text
CLONE fresh repo
READ README; BUILD and RUN frontend and backend
RUN all tests; IF any test fails: FIX and RETEST
RUN benchmark; VERIFY CSV contains 4 requested dataset sizes
CHECK dashboard actions and transaction history
REVIEW charts/results and explain complexity
TAG or mark final commit when both agree
```

**Done when:** A new person can follow README and reproduce the demo and benchmark results.

---

## Task status table (edit together)

Status options: `Not started`, `In progress`, `Partial starter`, `Completed`, `Blocked`. A starter file existing does **not** mean the task is completed.

| Task | Description | Initial status | Owner | Start date | Finish date | Completion commit |
|---|---|---|---|---|---|---|
| 0 | Starter ZIP, local run, GitHub and teammate setup | Partial starter | — | — | — | — |
| 1 | Transaction model and banking rules | Partial starter | — | — | — | — |
| 2 | Full HTML/CSS/JS dashboard | Partial starter | Erick | 2026-11-16 | — | — |
| 3 | Complete doubly linked list | Partial starter | — | — | — | — |
| 4 | Vector + four data sizes | In progress | Erick | 2026-11-23 | — | — |
| 5 | Linear/binary search + merge sort | Partial starter | — | — | — | — |
| 6 | Chrono performance tests + results | Not started | — | — | — | — |
| 7 | Browser ↔ C++ integration | Not started | — | — | — | — |
| 8 | Final verification and demo | Not started | — | — | — | — |

**Why Task 5 says Partial starter:** Linked-list linear search exists, but binary search, merge sort, and supporting tests do not.

## Shared commit history / work log

**Never make up past records.** Enter actual dates/times in **New York time (ET)**, actual Git hashes, and what was tested. Add a new row for meaningful commits, even if a task takes several days.

| Date (YYYY-MM-DD) | Time (HH:MM ET) | Person | Task | What changed / test result | Commit hash | Next step |
|---|---|---|---|---|---|---|
| — | — | — | — | — | — | — |

### After every coding session

1. Run/test your code, then check `git status`.
2. Commit your work, for example:

   ```bash
   git add .
   git commit -m "Task 3: add reverse traversal and removeById"
   ```

3. Get the **real** last commit with local time:

   ```bash
   git log -1 --format='%h | %ad | %an | %s' --date=format-local:'%Y-%m-%d %H:%M'
   ```

4. Add its hash/date/time/author, related task, and the actual work done to the table. If the task passed all tests, update its status and finish date.
5. Commit the tracker update:

   ```bash
   git add TASKS_AND_PROGRESS.md
   git commit -m "docs: record task progress"
   git push origin main
   ```

**Important:** A progress-log row records the earlier *code commit*; updating the log creates a new, separate documentation commit. GitHub's **Commits** page is the authoritative complete history. For fewer merge conflicts, each person can work on a branch and open a pull request to `main`; pull the newest tracker before editing.

## Suggested division of work (change freely)

- **Teammate A:** Task 2 UI and Task 7 frontend calls; helps verify Task 8.
- **Teammate B:** Tasks 3–6 C++/DSA/benchmark code; helps verify Task 7 and Task 8.
- **Both:** Task 0, Task 1 data design, test each other's work, review pull requests, and explain every module in the presentation.

**Study reminder:** Complete one small function, test it on 2–3 records, and explain why it works before moving to a million records. The target is a correct project you both understand—not just a large amount of code.
