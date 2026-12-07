#include <cmath>

#include "DoublyLinkedList.h"
#include <iostream>
#include <chrono>

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

// Add a transaction at the end
void DoublyLinkedList::pushBack(const Transaction& transaction) {
    Node* node = new Node(transaction);

    node->prev = tail_;

    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }

    tail_ = node;
    ++size_;
}

// Find a transaction by ID
const Transaction* DoublyLinkedList::findById(int id) const {
    for (Node* current = head_; current != nullptr; current = current->next) {
        if (current->data.transactionId == id) {
            return &current->data;
        }
    }

    return nullptr;
}

// Remove a transaction by ID
bool DoublyLinkedList::removeById(int id) {
    Node* current = head_;

    while (current != nullptr) {
        if (current->data.transactionId == id) {

            if (current->prev != nullptr) {
                current->prev->next = current->next;
            } else {
                head_ = current->next;
            }

            if (current->next != nullptr) {
                current->next->prev = current->prev;
            } else {
                tail_ = current->prev;
            }

            delete current;
            --size_;

            return true;
        }

        current = current->next;
    }

    return false;
}

// Return the number of transactions
std::size_t DoublyLinkedList::size() const {
    return size_;
}

bool DoublyLinkedList::empty() const {
    return size_ == 0;
}

// Print transactions from first to last
void DoublyLinkedList::print() const {
    for (Node* current = head_; current != nullptr; current = current->next) {
        std::cout << "ID " << current->data.transactionId << " | "
                  << current->data.merchantCategory << " | "
                  << current->data.amount << '\n';
    }
}

// Print transactions from last to first
void DoublyLinkedList::printReverse() const {
    for (Node* current = tail_; current != nullptr; current = current->prev) {
        std::cout << "ID " << current->data.transactionId << " | "
                  << current->data.merchantCategory << " | "
                  << current->data.amount << '\n';
    }
}

// Merge two sorted lists
DoublyLinkedList::Node* DoublyLinkedList::merge(Node* left, Node* right) {
    Node* result = nullptr;
    Node* last = nullptr;

    while (left != nullptr && right != nullptr) {
        Node* selected;

        if (left->data.amount <= right->data.amount) {
            selected = left;
            left = left->next;
        } else {
            selected = right;
            right = right->next;
        }

        selected->prev = last;
        selected->next = nullptr;

        if (last != nullptr) {
            last->next = selected;
        } else {
            result = selected;
        }

        last = selected;
    }

    Node* remaining = (left != nullptr) ? left : right;

    while (remaining != nullptr) {
        Node* selected = remaining;
        remaining = remaining->next;

        selected->prev = last;
        selected->next = nullptr;

        if (last != nullptr) {
            last->next = selected;
        } else {
            result = selected;
        }

        last = selected;
    }

    return result;
}

// Divide the list and sort each half
DoublyLinkedList::Node* DoublyLinkedList::mergeSortNodes(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    Node* slow = head;
    Node* fast = head->next;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* second = slow->next;
    slow->next = nullptr;

    if (second != nullptr) {
        second->prev = nullptr;
    }

    Node* left = mergeSortNodes(head);
    Node* right = mergeSortNodes(second);

    return merge(left, right);
}

// Sort transactions by amount
void DoublyLinkedList::mergeSort() {
    if (size_ < 2) {
        return;
    }

    head_ = mergeSortNodes(head_);

    tail_ = head_;

    while (tail_ != nullptr && tail_->next != nullptr) {
        tail_ = tail_->next;
    }
}

// Benchmark operations
void DoublyLinkedList::benchmarkOperations() {
    using namespace std::chrono;

    auto start = high_resolution_clock::now();

    // Measure search
    if (head_ != nullptr) {
        findById(head_->data.transactionId);
    }

    auto end = high_resolution_clock::now();

    auto searchTime = duration_cast<nanoseconds>(end - start);

    std::cout << "Search time: "
              << searchTime.count() << " ns\n";

    // Measure sorting
    start = high_resolution_clock::now();

    mergeSort();

    end = high_resolution_clock::now();

    auto sortTime = duration_cast<nanoseconds>(end - start);

    std::cout << "Merge sort time: "
              << sortTime.count() << " ns\n";
}

// Delete all nodes
void DoublyLinkedList::clear() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }

    tail_ = nullptr;
    size_ = 0;
}

void DoublyLinkedList::printBackward() const {
    printReverse();
}


// Find the first transaction belonging to a customer.
// Linear search: O(n) worst-case.
const Transaction* DoublyLinkedList::findByCustomerId(
    int customerId
) const {
    const Node* current = head_;

    while (current != nullptr) {
        if (current->data.customerId == customerId) {
            return &current->data;
        }

        current = current->next;
    }

    return nullptr;
}


// Count transactions matching a purchase amount.
// Linear scan: O(n).
std::size_t DoublyLinkedList::countByAmount(
    long long thresholdCents,
    bool greaterThan
) const {
    std::size_t matches = 0;
    const Node* current = head_;

    while (current != nullptr) {
        // Compare amounts using integer cents.
        long long amountCents =
            std::llround(current->data.amount * 100.0);

        bool match = greaterThan
            ? amountCents > thresholdCents
            : amountCents == thresholdCents;

        if (match) {
            ++matches;
        }

        current = current->next;
    }

    return matches;
}
