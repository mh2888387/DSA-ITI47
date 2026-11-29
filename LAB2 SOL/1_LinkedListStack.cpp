#include <iostream>
#include <stdexcept>

class LinkedListStack
{
    struct Node
    {
        int value;
        Node* next;
    };

    Node* head = nullptr;
    int count = 0;

public:
    LinkedListStack() = default;

    // The stack owns its nodes, so copying is disabled.
    LinkedListStack(const LinkedListStack&) = delete;
    LinkedListStack& operator=(const LinkedListStack&) = delete;

    ~LinkedListStack()
    {
        clear();
    }

    void push(int value)
    {
        head = new Node{value, head};
        ++count;
    }

    void pop()
    {
        if (empty())
        {
            throw std::underflow_error("Cannot pop an empty stack");
        }

        Node* oldHead = head;
        head = head->next;
        delete oldHead;
        --count;
    }

    int top() const
    {
        if (empty())
        {
            throw std::underflow_error("The stack is empty");
        }

        return head->value;
    }

    bool empty() const
    {
        return head == nullptr;
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        while (!empty())
        {
            pop();
        }
    }
};

int main()
{
    LinkedListStack stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    std::cout << "Top: " << stack.top() << '\n';
    stack.pop();
    std::cout << "Top after pop: " << stack.top() << '\n';
    std::cout << "Size: " << stack.size() << '\n';

    stack.clear();
    std::cout << "Empty after clear: " << std::boolalpha << stack.empty() << '\n';

    return 0;
}
