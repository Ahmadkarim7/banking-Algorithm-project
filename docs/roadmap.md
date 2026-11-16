# Project roadmap

This is a suggested task order based on the proposal; assign ownership together.

- [x] Create repository structure
- [x] Create a sample dashboard and basic transaction/list starter
- [ ] Build interactive simulated account features in JavaScript
- [ ] Implement all doubly linked list operations and tests
- [ ] Implement vector comparison, search, and merge sort
- [ ] Generate simulated datasets (1,000; 10,000; 100,000; 1,000,000)
- [ ] Measure operations with `std::chrono`
- [ ] Compare measured timings with theoretical complexities
- [ ] Decide whether/how the dashboard will call C++ (not defined in proposal)
- [ ] Prepare demo, charts, and findings

## Collaboration

Create one GitHub issue per feature. Use descriptive branches (`frontend/dashboard`, `backend/merge-sort`) and submit pull requests. Keep generated large data files out of Git.



 ## Task 1 — Transaction Model and Basic Banking Rules

We reviewed the transaction structure used by our Kaggle dataset.
The dataset includes transaction ID, customer ID, timestamp, amount,
merchant category, fraud status, year, and month.

For our simulated banking application, we created a BankAccount
class that stores an account number and balance.

We decided to store account balances using integer cents to avoid
floating-point rounding problems. The Kaggle transaction amounts
remain doubles for compatibility with the CSV loader.

We implemented deposit, withdrawal, and transfer functions.

Banking rules:
- Amounts must be positive.
- Withdrawals cannot exceed the available balance.
- Transfers require two different accounts.
- Transfers cannot exceed the available balance.
- Demo transaction IDs are unique and increasing.

We also created a BankingTransaction structure containing:
transaction ID, account number, type, amount, date, and balance after
the transaction.

Testing:
- Deposit $100 into an account starting with $500.
- Withdraw $30.
- Reject a withdrawal larger than the balance.
- Transfer $200 between checking and savings.
- Print three sample transactions with unique IDs.

The BankAccount tests and sample transaction test passed.
```

Only keep the last sentence after both tests have actually passed.

## Step 3 — Verify and commit

Run these commands:

```bash
make test
make test-transaction
make run
```

If all three succeed, Task 1's planned demonstration is complete.

Before committing, make sure your `.gitignore` excludes the new executable:

```gitignore
transaction_test
```

Then check your files:

```bash
git status
```

Update the Task 1 row in `TASKS_AND_PROGRESS.md` to **Completed**, and record the actual test results. Commit your changes:

```bash
git add Makefile backend/include/BankAccount.h \
backend/include/BankingTransaction.h \
backend/src/BankAccount.cpp \
backend/tests/bank_account_test.cpp \
backend/tests/transaction_test.cpp \
docs/roadmap.md TASKS_AND_PROGRESS.md .gitignore

git commit -m "Task 1: implement basic banking model and tests"
```