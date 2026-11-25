#pragma once

#include <cstddef>
#include <deque>
#include <stdexcept>
#include <vector>

namespace ps::linear_ds {

struct ListNode {
    long long value;
    ListNode* next;
};

class NodePool {
public:
    ListNode* make(long long value, ListNode* next = nullptr) {
        nodes_.push_back({value, next});
        return &nodes_.back();
    }

    ListNode* from_vector(const std::vector<long long>& values) {
        ListNode* head = nullptr;
        for (std::size_t i = values.size(); i-- > 0;) head = make(values[i], head);
        return head;
    }

private:
    std::deque<ListNode> nodes_;
};

inline std::vector<long long> to_vector(const ListNode* head, std::size_t limit = 1'000'000) {
    std::vector<long long> values;
    for (; head != nullptr; head = head->next) {
        if (values.size() == limit) throw std::length_error("list too long or cyclic");
        values.push_back(head->value);
    }
    return values;
}

inline ListNode* reverse(ListNode* head) {
    ListNode* previous = nullptr;
    while (head != nullptr) {
        ListNode* next = head->next;
        head->next = previous;
        previous = head;
        head = next;
    }
    return previous;
}

inline ListNode* middle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

inline ListNode* merge_sorted(ListNode* a, ListNode* b) {
    ListNode dummy{0, nullptr};
    ListNode* tail = &dummy;
    while (a != nullptr && b != nullptr) {
        if (b->value < a->value) {
            tail->next = b;
            b = b->next;
        } else {
            tail->next = a;
            a = a->next;
        }
        tail = tail->next;
    }
    tail->next = a != nullptr ? a : b;
    return dummy.next;
}

inline ListNode* remove_nth_from_end(ListNode* head, std::size_t n) {
    if (n == 0) throw std::out_of_range("n must be positive");
    ListNode dummy{0, head};
    ListNode* fast = &dummy;
    for (std::size_t i = 0; i < n; ++i) {
        if (fast->next == nullptr) throw std::out_of_range("n is larger than the list");
        fast = fast->next;
    }
    ListNode* slow = &dummy;
    while (fast->next != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }
    slow->next = slow->next->next;
    return dummy.next;
}

inline ListNode* cycle_start(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            ListNode* from_head = head;
            while (from_head != slow) {
                from_head = from_head->next;
                slow = slow->next;
            }
            return from_head;
        }
    }
    return nullptr;
}

inline bool has_cycle(ListNode* head) {
    return cycle_start(head) != nullptr;
}

inline long long find_duplicate(const std::vector<long long>& nums) {
    if (nums.size() < 2) throw std::invalid_argument("need at least two values");
    const auto next = [&](long long i) { return nums[static_cast<std::size_t>(i)]; };
    long long slow = next(0);
    long long fast = next(next(0));
    while (slow != fast) {
        slow = next(slow);
        fast = next(next(fast));
    }
    slow = 0;
    while (slow != fast) {
        slow = next(slow);
        fast = next(fast);
    }
    return slow;
}

class DoublyLinkedList {
public:
    struct Node {
        long long value;
        Node* prev;
        Node* next;
    };

    DoublyLinkedList() {
        sentinel_.prev = &sentinel_;
        sentinel_.next = &sentinel_;
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    Node* push_front(long long value) { return insert_after(&sentinel_, value); }
    Node* push_back(long long value) { return insert_after(sentinel_.prev, value); }

    void erase(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        --size_;
    }

    void move_to_front(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        link_after(&sentinel_, node);
    }

    Node* front() { return size_ == 0 ? nullptr : sentinel_.next; }
    Node* back() { return size_ == 0 ? nullptr : sentinel_.prev; }
    std::size_t size() const { return size_; }

    std::vector<long long> to_vector() const {
        std::vector<long long> values;
        for (const Node* node = sentinel_.next; node != &sentinel_; node = node->next) values.push_back(node->value);
        return values;
    }

    std::vector<long long> to_vector_backwards() const {
        std::vector<long long> values;
        for (const Node* node = sentinel_.prev; node != &sentinel_; node = node->prev) values.push_back(node->value);
        return values;
    }

private:
    Node sentinel_{0, nullptr, nullptr};
    std::deque<Node> storage_;
    std::size_t size_ = 0;

    Node* insert_after(Node* position, long long value) {
        storage_.push_back({value, nullptr, nullptr});
        Node* node = &storage_.back();
        link_after(position, node);
        ++size_;
        return node;
    }

    static void link_after(Node* position, Node* node) {
        node->prev = position;
        node->next = position->next;
        position->next->prev = node;
        position->next = node;
    }
};

}
