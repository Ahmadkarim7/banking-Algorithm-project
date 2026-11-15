#include "DoublyLinkedList.h"
#include <iostream>

DoublyLinkedList::~DoublyLinkedList() { clear(); }

void DoublyLinkedList::pushBack(const Transaction& transaction) {
    Node* node = new Node(transaction);
    node->prev = tail_;
    if (tail_) tail_->next = node;
    else head_ = node;
    tail_ = node;
    ++size_;
}

const Transaction* DoublyLinkedList::findById(int id) const {
    for (Node* current = head_; current != nullptr; current = current->next) {
        if (current->data.transactionId == id) return &current->data;
    }
    return nullptr;
}

std::size_t DoublyLinkedList::size() const { return size_; }

void DoublyLinkedList::print() const {
    for (Node* current = head_; current != nullptr; current = current->next) {
        std::cout << "ID " << current->data.transactionId << " | "
                  << current->data.merchantCategory << " | " << current->data.amount << '\n';
    }
}

void DoublyLinkedList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}
