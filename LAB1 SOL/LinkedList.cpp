#include <iostream>
#include <stdexcept>

class Node
{
public:
    Node* prev;
    Node* next;
    int data;

    explicit Node(int data) : prev(nullptr), next(nullptr), data(data)
    {
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0)
    {
    }

    ~LinkedList()
    {
        while (head != nullptr)
        {
            Node* oldHead = head;
            head = head->next;
            delete oldHead;
        }
    }

    // Each node belongs to this list, so a shallow copy would be unsafe.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void add(int data)
    {
        Node* node = new Node(data);
        node->prev = tail;

        if (tail == nullptr)
        {
            head = node;
        }
        else
        {
            tail->next = node;
        }

        tail = node;
        ++count;
    }

    void display() const
    {
        if (head == nullptr)
        {
            std::cout << "Linked list Empty\n";
            return;
        }

        for (Node* current = head; current != nullptr; current = current->next)
        {
            std::cout << current->data << '\t';
        }
        std::cout << '\n';
    }

    bool searchNodeBydata(int data) const
    {
        return getNodeUsingData(data) != nullptr;
    }

    void removeNode(int data)
    {
        Node* node = getNodeUsingData(data);
        if (node == nullptr)
        {
            std::cout << "Element Not found to delete\n";
            return;
        }

        if (node->prev == nullptr)
        {
            head = node->next;
        }
        else
        {
            node->prev->next = node->next;
        }

        if (node->next == nullptr)
        {
            tail = node->prev;
        }
        else
        {
            node->next->prev = node->prev;
        }

        delete node;
        --count;
    }

    void InsertAfter(int data, int afterData)
    {
        Node* target = getNodeUsingData(afterData);
        if (target == nullptr)
        {
            return;
        }

        Node* node = new Node(data);
        node->prev = target;
        node->next = target->next;

        if (target->next == nullptr)
        {
            tail = node;
        }
        else
        {
            target->next->prev = node;
        }

        target->next = node;
        ++count;
    }

    void InsertBefore(int data, int beforeData)
    {
        Node* target = getNodeUsingData(beforeData);
        if (target == nullptr)
        {
            return;
        }

        Node* node = new Node(data);
        node->prev = target->prev;
        node->next = target;

        if (target->prev == nullptr)
        {
            head = node;
        }
        else
        {
            target->prev->next = node;
        }

        target->prev = node;
        ++count;
    }

    int GetCount() const
    {
        return count;
    }

    int GetDataByIndex(int index) const
    {
        if (index < 0 || index >= count)
        {
            throw std::out_of_range("Linked list index is out of range");
        }

        Node* current = head;
        for (int i = 0; i < index; ++i)
        {
            current = current->next;
        }
        return current->data;
    }

    int operator[](int index) const
    {
        return GetDataByIndex(index);
    }

private:
    Node* getNodeUsingData(int data) const
    {
        for (Node* current = head; current != nullptr; current = current->next)
        {
            if (current->data == data)
            {
                return current;
            }
        }

        return nullptr;
    }
};

int main()
{
    LinkedList list;
    list.add(10);
    list.add(30);

    list.InsertAfter(20, 10);
    list.InsertBefore(5, 10);
    list.InsertAfter(40, 30);

    std::cout << "List after insertions: ";
    list.display();
    std::cout << "Node count: " << list.GetCount() << '\n';
    std::cout << "GetDataByIndex(2): " << list.GetDataByIndex(2) << '\n';
    std::cout << "list[4]: " << list[4] << '\n';

    return 0;
}
