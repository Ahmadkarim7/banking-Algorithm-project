# Banking Application UI and DSA Performance Project

CSCI 374 team project — a simulated banking dashboard and a C++ data structures / algorithms performance study.

> **Educational simulation only.** No actual money, bank accounts, or banking service is connected.

## Repository map

```text
banking-dsa-project/
├── frontend/                  # HTML, CSS, JavaScript banking dashboard
│   ├── index.html
│   ├── css/style.css
│   ├── js/app.js
│   └── assets/.gitkeep
├── backend/                   # C++ transactions and DSA experiments
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── Transaction.h
│   │   └── DoublyLinkedList.h
│   ├── src/
│   │   ├── main.cpp
│   │   └── DoublyLinkedList.cpp
│   ├── tests/README.md
│   └── README.md
├── docs/                      # Team notes, decisions, and project plan
│   └── roadmap.md
├── results/                   # Benchmark outputs / charts later
│   └── README.md
├── .gitignore
└── README.md
```

## Quick start

**Frontend:** Open `frontend/index.html` in a browser. It currently shows **sample data**; the UI is not connected to C++.

**Backend (C++17 and CMake required):**

```bash
cmake -S backend -B backend/build
cmake --build backend/build
./backend/build/banking_dsa
```

The C++ starter executable creates a small doubly linked list and prints its transactions. Algorithms, large datasets, benchmarks, and frontend/backend integration are future work.

## What we plan to build (from project proposal)

- Banking UI: account overview, balance, deposits, withdrawals, transfers, transaction history.
- Transaction records: ID, account number, type, amount, date, and resulting balance.
- Compare a **doubly linked list** with a **C++ vector**.
- Search: linear search in the list vs. binary search in a **sorted** vector.
- Sort: merge sort by ID, amount, or date.
- Measure insertion, deletion, search, and sort using `std::chrono`.
- Evaluate simulated datasets around 1,000 / 10,000 / 100,000 / 1,000,000 records.

## Working together on GitHub

1. One teammate creates a new **empty** GitHub repository.
2. Upload all contents of this folder, including hidden `.gitignore`, or push with Git (see below).
3. In the GitHub repository: **Settings → Collaborators → Add people**; invite the other teammate.
4. Each person clones the repository. Make a separate feature branch, commit changes, and open a pull request before merging.

```bash
git init
git add .
git commit -m "Initial project structure"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/YOUR-REPO.git
git push -u origin main
```

If the remote GitHub repo already has a README or files, pull and reconcile first instead of blindly pushing.

## Suggested responsibilities

- **Frontend:** dashboard layout and simulated banking interactions.
- **Backend:** data structures, algorithms, generated records, timing.
- **Both:** integration decisions, testing, final demo, and written performance analysis.

See `docs/roadmap.md` for a suggested sequence. Do not commit real customer data or credentials.
