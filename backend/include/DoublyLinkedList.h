#pragma once
#include "Transaction.h"
#include <cstddef>

class DoublyLinkedList {
private:
    struct Node {
        Transaction data;
        Node* prev;
        Node* next;
        explicit Node(const Transaction& transaction) : data(transaction), prev(nullptr), next(nullptr) {}
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList();
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void pushBack(const Transaction& transaction);
    const Transaction* findById(int id) const; // Linear search, O(n).
    std::size_t size() const;
    void print() const;
    void clear();
    // TODO: removeById, mergeSort, reverse traversal, and benchmark operations.
};
