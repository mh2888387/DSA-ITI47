#include <iostream>
#include <utility>
using namespace std;
class LinkedList
{
    struct Node
    {
        int data;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList()
    {
        while (head != nullptr)
        {
            Node* oldHead = head;
            head = head->next;
            delete oldHead;
        }
    }

    void add(int data)
    {
        Node* node = new Node{data, nullptr};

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
        for (const Node* current = head; current != nullptr; current = current->next)
        {
            std::cout << ' ' << current->data;
        }
        std::cout << '\n';
    }

    void bubbleSort()
    {
        // Each pass moves the largest remaining value to the end of the unsorted part.
        Node* sortedStart = nullptr;
        while (sortedStart != head)
        {
            bool swapped = false;
            Node* current = head;

            while (current->next != sortedStart)
            {
                if (current->data > current->next->data)
                {
                    std::swap(current->data, current->next->data);
                    swapped = true;
                }
                current = current->next;
            }

            if (!swapped)
            {
                break;
            }

            sortedStart = current;
        }
    }

    void selectionSort()
    {
        for (Node* current = head; current != nullptr; current = current->next)
        {
            Node* smallest = current;
            for (Node* candidate = current->next; candidate != nullptr; candidate = candidate->next)
            {
                if (candidate->data < smallest->data)
                {
                    smallest = candidate;
                }
            }

            std::swap(current->data, smallest->data);
        }
    }

    // Requires ascending order. Returns a zero-based index or -1 if absent.
    int binarySearch(int target) const
    {
        int low = 0;
        int high = count;
        const Node* first = head;

        while (low < high)
        {
            int middle = low + (high - low) / 2;
            const Node* middleNode = first;

            // Start at the first node in the remaining range.
            for (int index = low; index < middle; ++index)
            {
                middleNode = middleNode->next;
            }

            if (middleNode->data == target)
            {
                return middle;
            }

            if (middleNode->data < target)
            {
                low = middle + 1;
                first = middleNode->next;
            }
            else
            {
                high = middle;
            }
        }

        return -1;
    }
};

int main()
{
    int values[] = {29, 10, -3, 14, 10};
    LinkedList bubbleList;
    LinkedList selectionList;

    for (int value : values)
    {
        bubbleList.add(value);
        selectionList.add(value);
    }

    bubbleList.bubbleSort();
    cout << "List after bubble sort:";
    bubbleList.display();

    selectionList.selectionSort();
    cout << "List after selection sort:";
    selectionList.display();

    cout << "Index of 14: " << selectionList.binarySearch(14) << '\n';
    cout << "Index of 99: " << selectionList.binarySearch(99) << '\n';

    return 0;
}
