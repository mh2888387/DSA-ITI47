#include <iostream>
#include <stdexcept>

class CircularQueue
{
    static const int capacity = 5;
    int values[capacity]{};
    int frontIndex = 0;
    int count = 0;

public:
    void enqueue(int value)
    {
        if (full())
        {
            throw std::overflow_error("The queue is full");
        }

        // The next free position is count steps from the front.
        int nextIndex = (frontIndex + count) % capacity;
        values[nextIndex] = value;
        ++count;
    }

    void dequeue()
    {
        if (empty())
        {
            throw std::underflow_error("Cannot dequeue an empty queue");
        }

        frontIndex = (frontIndex + 1) % capacity;
        --count;
    }

    int front() const
    {
        if (empty())
        {
            throw std::underflow_error("The queue is empty");
        }

        return values[frontIndex];
    }

    int back() const
    {
        if (empty())
        {
            throw std::underflow_error("The queue is empty");
        }

        return values[(frontIndex + count - 1) % capacity];
    }

    bool empty() const
    {
        return count == 0;
    }

    bool full() const
    {
        return count == capacity;
    }

    int size() const
    {
        return count;
    }
};

int main()
{
    CircularQueue queue;
    for (int value = 10; value <= 50; value += 10)
    {
        queue.enqueue(value);
    }
    std::cout << "Full: " << std::boolalpha << queue.full() << '\n';

    queue.dequeue();
    queue.dequeue();
    queue.enqueue(60);
    queue.enqueue(70);

    std::cout << "Front: " << queue.front() << ", back: " << queue.back()
              << ", size: " << queue.size() << '\n';

    std::cout << "Queue after wrap-around:";
    while (!queue.empty())
    {
        std::cout << ' ' << queue.front();
        queue.dequeue();
    }
    std::cout << '\n';

    return 0;
}
