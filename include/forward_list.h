#ifndef FORWARD_LIST_H
#define FORWARD_LIST_H

#include <cstddef>
#include <stdexcept>
#include <iterator>
#include <ostream>
#include <utility>
#include <memory>

template <typename T>
class ForwardList {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* head = nullptr; //указатель на первый узел списка

public:
    class const_iterator;

    class iterator {
    private:
        Node* current = nullptr;

        explicit iterator(Node* node) : current(node) {}

        friend class ForwardList;
        friend class const_iterator;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() = default;

        T& operator*() const {
            return current->data;
        }

        T* operator->() const {
            return std::addressof(current->data);
        }

        iterator& operator++() {
            current = current->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
    };

    class const_iterator {
    private:
        const Node* current = nullptr;

        explicit const_iterator(const Node* node) : current(node) {}

        friend class ForwardList;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        const_iterator() = default;

        const_iterator(const iterator& other) : current(other.current) {}

        const T& operator*() const {
            return current->data;
        }

        const T* operator->() const {
            return std::addressof(current->data);
        }

        const_iterator& operator++() {
            current = current->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        friend bool operator==(const const_iterator& a, const const_iterator& b) {
            return a.current == b.current;
        }

        friend bool operator!=(const const_iterator& a, const const_iterator& b) {
            return !(a == b);
        }
    };

    ForwardList() = default;

    explicit ForwardList(std::size_t n, const T& value = T()) {
        try {
            for (std::size_t i = 0; i < n; i++) {
                push_front(value);
            }
        }
        catch (...) {
            clear();
            throw;
        }
    }

    ForwardList(const ForwardList& other) {
        Node** link = &head; //указатель на место для следующего узла
        try {
            for (const Node* cur = other.head; cur != nullptr; cur = cur->next) {
                *link = new Node{cur->data, nullptr};
                link = &((*link)->next);
            }
        }
        catch (...) {
            clear();
            throw;
        }
    }

    ForwardList(ForwardList&& other) noexcept : head(other.head) {
        other.head = nullptr;
    }

    ForwardList& operator=(ForwardList other) {
        std::swap(head, other.head);
        return *this;
    }

    ~ForwardList() {
        clear();
    }

    void push_front(const T& value) {
        head = new Node{value, head};
    }

    void pop_front() {
        if (head == nullptr) {
            throw std::out_of_range("Cannot pop from an empty list");
        }
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }

    T& front() {
        if (head == nullptr) {
            throw std::out_of_range("Cannot get front element from an empty list");
        }
        return head->data;
    }

    const T& front() const {
        if (head == nullptr) {
            throw std::out_of_range("Cannot get front element from an empty list");
        }
        return head->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    std::size_t size() const {
        std::size_t count = 0;
        for (const Node* cur = head; cur != nullptr; cur = cur->next) {
            count++;
        }
        return count;
    }

    void clear() {
        while (head != nullptr) {
            pop_front();
        }
    }

    iterator insert_after(iterator pos, const T& value) {
        if (pos.current == nullptr) {
            throw std::out_of_range("Invalid insertion position");
        }
        Node* node = new Node{value, pos.current->next};
        pos.current->next = node;
        return iterator(node);
    }

    iterator erase_after(iterator pos) {
        if (pos.current == nullptr || pos.current->next == nullptr) {
            throw std::out_of_range("Invalid removal position");
        }
        Node* tmp = pos.current->next;
        pos.current->next = tmp->next;
        delete tmp;
        return iterator(pos.current->next);
    }

    iterator begin() {
        return iterator(head);
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(head);
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

    void remove_middle() {
        if (head == nullptr) {
            return;
        }

        Node* slow = head;
        Node* fast = head;
        Node* prev = nullptr;
        Node* before_prev = nullptr;

        while (fast != nullptr && fast->next != nullptr) {
            before_prev = prev;
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        if (fast == nullptr) { //четное количество узлов
            if (before_prev == nullptr) {
                head = slow->next;
            }
            else {
                before_prev->next = slow->next;
            }
            delete prev;
            delete slow;
        }
        else { //нечетное количество узлов
            if (prev == nullptr) {
                head = slow->next;
            }
            else {
                prev->next = slow->next;
            }
            delete slow;
        }
    }

    friend std::ostream& operator<<(std::ostream& out, const ForwardList& list) {
        for (auto it = list.begin(); it != list.end(); ++it) {
            out << *it << " ";
        }
        return out;
    }
};

#endif
