#include <iostream>
#include <stdexcept>

class MyVector
{
    int* elements;
    int length;
    int allocatedCapacity;

public:
    MyVector() : elements(new int[2]), length(0), allocatedCapacity(2)
    {
    }

    ~MyVector()
    {
        delete[] elements;
    }

    // The vector owns its array, so a shallow copy would be unsafe.
    MyVector(const MyVector&) = delete;
    MyVector& operator=(const MyVector&) = delete;

    int size() const
    {
        return length;
    }

    int capacity() const
    {
        return allocatedCapacity;
    }

    int& operator[](int index)
    {
        if (index < 0 || index >= length)
        {
            throw std::out_of_range("Vector index is out of range");
        }

        return elements[index];
    }

    void push_back(int value)
    {
        if (length == allocatedCapacity)
        {
            int newCapacity = allocatedCapacity * 2;
            int* newElements = new int[newCapacity];

            for (int i = 0; i < length; ++i)
            {
                newElements[i] = elements[i];
            }

            delete[] elements;
            elements = newElements;
            allocatedCapacity = newCapacity;
        }

        elements[length] = value;
        ++length;
    }

    void pop_back()
    {
        if (length > 0)
        {
            --length;
        }
    }

    void clear()
    {
        length = 0;
    }
};

int main()
{
    MyVector numbers;
    std::cout << "Initial capacity: " << numbers.capacity() << '\n';

    for (int value = 10; value <= 90; value += 10)
    {
        int previousCapacity = numbers.capacity();
        numbers.push_back(value);
        if (numbers.capacity() != previousCapacity)
        {
            std::cout << "Grew to capacity: " << numbers.capacity() << '\n';
        }
    }

    numbers[1] = 25;
    numbers.pop_back();

    std::cout << "Contents after editing index 1 and removing the last item:";
    for (int i = 0; i < numbers.size(); ++i)
    {
        std::cout << ' ' << numbers[i];
    }
    std::cout << '\n';

    numbers.clear();
    std::cout << "After clear, size = " << numbers.size()
              << ", capacity = " << numbers.capacity() << '\n';

    return 0;
}
