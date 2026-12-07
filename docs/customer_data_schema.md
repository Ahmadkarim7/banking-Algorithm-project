# Customer Banking Data Structure

## 1. Original Transactions
File: data/transactions.csv

The original dataset is read-only.
The application must never overwrite these records.

## 2. Customer Accounts
File: data/accounts.csv

Columns:
customer_id,account_number,account_type,balance_cents

Each valid customer may have:
- One checking account
- One savings account

Balances are stored as integer cents.

## 3. Generated Transactions
File: data/generated_transactions.csv

Columns:
transaction_id,customer_id,transaction_timestamp,amount,merchant_category,is_fraud,year,month

New banking transactions use this format so they can
be loaded alongside original transactions.

New transaction IDs must not conflict with existing IDs.

## 4. Banking Activity Details
File: data/banking_activity.csv

Columns:
transaction_id,customer_id,account_number,action,amount_cents,balance_after_cents,related_transaction_id

This file records account-specific information.

A transfer creates two linked activity records:
- Transfer Out from the source account
- Transfer In to the destination account

## 5. Banking Rules

- Verify the customer ID before accessing accounts.
- Reject invalid transaction amounts.
- Reject withdrawals with insufficient funds.
- Keep customer balances independent.
- Save successful banking actions to separate files.
- Preserve the original dataset.
- Keep account updates and transaction records consistent.

## 6. Algorithm Demonstration

The Search Lab will use original and generated
transactions as one searchable collection.

Linked List Linear Search: O(n)
Sorted Vector Binary Search: O(log n)

Actual C++ execution times will be reported in
microseconds (us).

Sorting or index preparation is measured separately.

## 7. Implementation Status

This document defines the planned file structure.
Persistent storage and frontend/backend integration
still need to be implemented and tested.
