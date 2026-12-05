#pragma once
// A first-in, first-out queue built on a singly linked list.
//
//   head_                                tail_
//     |                                    |
//     v                                    v
//   [ A | next ] -> [ B | next ] -> [ C | null ]
//
// enqueue() adds at the tail, dequeue() removes from the head, and both are
// O(1) because we keep a pointer to each end. Each node owns the next one
// through a unique_ptr, so memory is freed automatically.
//
// It's a template so it can hold any type. Template code has to live in the
// header, which is why there's no Queue.cpp.

#include <cassert>
#include <cstddef>
#include <memory>
#include <utility>

template <typename T>
class Queue
{
public:
    Queue() = default;
    ~Queue() { clear(); }

    // Copying would need a deep copy of every node; we never need it, so it's disabled.
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Adds a value to the back of the queue.
    void enqueue(T value)
    {
        auto node = std::make_unique<Node>(std::move(value));
        Node* newTail = node.get();

        if (tail_ == nullptr) // queue was empty: the new node is also the head
            head_ = std::move(node);
        else
            tail_->next = std::move(node);

        tail_ = newTail;
        ++size_;
    }

    // Removes the value at the front of the queue. The queue must not be empty.
    void dequeue()
    {
        assert(!empty() && "dequeue() called on an empty queue");
        if (empty())
            return;

        head_ = std::move(head_->next); // the old head is deleted here
        if (head_ == nullptr)           // queue is now empty
            tail_ = nullptr;
        --size_;
    }

    // The value at the front of the queue. The queue must not be empty.
    T& front()
    {
        assert(!empty() && "front() called on an empty queue");
        return head_->value;
    }

    const T& front() const
    {
        assert(!empty() && "front() called on an empty queue");
        return head_->value;
    }

    bool empty() const { return head_ == nullptr; }
    std::size_t size() const { return size_; }

    // Removes everything. Done one node at a time (rather than letting the
    // unique_ptr chain delete itself recursively) so a very long queue
    // can't overflow the call stack.
    void clear()
    {
        while (!empty())
            dequeue();
    }

private:
    struct Node
    {
        explicit Node(T v) : value(std::move(v)) {}

        T value;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> head_; // front of the queue (next to be removed)
    Node* tail_ = nullptr;       // back of the queue (last added); not owned
    std::size_t size_ = 0;
};
