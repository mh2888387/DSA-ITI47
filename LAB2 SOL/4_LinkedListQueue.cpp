#include <iostream>
#include <stdexcept>

class LinkedListQueue
{
    struct Node
    {
        int value;
        Node* next;
    };

    Node* frontNode = nullptr;
    Node* rearNode = nullptr;
    int count = 0;

public:
    LinkedListQueue() = default;

    // The queue owns its nodes, so copying is disabled.
    LinkedListQueue(const LinkedListQueue&) = delete;
    LinkedListQueue& operator=(const LinkedListQueue&) = delete;

    ~LinkedListQueue()
    {
        clear();
    }

    void enqueue(int value)
    {
        Node* node = new Node{value, nullptr};

        if (empty())
        {
            frontNode = node;
        }
        else
        {
            rearNode->next = node;
        }

        rearNode = node;
        ++count;
    }

    void dequeue()
    {
        if (empty())
        {
            throw std::underflow_error("Cannot dequeue an empty queue");
        }

        Node* oldFront = frontNode;
        frontNode = frontNode->next;
        delete oldFront;
        --count;

        if (empty())
        {
            rearNode = nullptr;
        }
    }

    int front() const
    {
        if (empty())
        {
            throw std::underflow_error("The queue is empty");
        }

        return frontNode->value;
    }

    int back() const
    {
        if (empty())
        {
            throw std::underflow_error("The queue is empty");
        }

        return rearNode->value;
    }

    bool empty() const
    {
        return frontNode == nullptr;
    }

    bool full() const
    {
        // Nodes are allocated as needed, with no fixed capacity.
        return false;
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        while (!empty())
        {
            dequeue();
        }
    }
};

int main()
{
    LinkedListQueue queue;
    queue.enqueue(10);
    queue.enqueue(20);

    std::cout << "Front: " << queue.front() << ", back: " << queue.back() << '\n';
    queue.dequeue();
    queue.dequeue();
    std::cout << "Empty after removing the last node: "
              << std::boolalpha << queue.empty() << '\n';

    queue.enqueue(30);
    std::cout << "Front after reusing the queue: " << queue.front() << '\n';
    queue.clear();
    std::cout << "Size after clear: " << queue.size() << '\n';

    return 0;
}
