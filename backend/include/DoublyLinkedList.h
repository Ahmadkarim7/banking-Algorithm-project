
#pragma once

#include "Transaction.h"
#include <cstddef>

class DoublyLinkedList {
private:
    struct Node {
        Transaction data;
        Node* prev;
        Node* next;

        explicit Node(const Transaction& transaction)
            : data(transaction), prev(nullptr), next(nullptr) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    // Helper functions for merge sort
    Node* merge(Node* left, Node* right);
    Node* mergeSortNodes(Node* head);

public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList();

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void pushBack(const Transaction& transaction);
    const Transaction* findById(int id) const;
    const Transaction* findByCustomerId(int customerId) const;
    std::size_t countByAmount(
        long long thresholdCents,
        bool greaterThan
    ) const;
    bool removeById(int id);

    std::size_t size() const;
    bool empty() const;

    void print() const;
    void printReverse() const;
    void printBackward() const;

    void mergeSort();
    void benchmarkOperations();

    void clear();
};
