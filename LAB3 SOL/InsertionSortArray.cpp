#include <iostream>

void insertionSort(int values[], int size)
{
    for (int i = 1; i < size; ++i)
    {
        int value = values[i];
        int position = i;

        // Shift larger elements right to make room for value.
        while (position > 0 && values[position - 1] > value)
        {
            values[position] = values[position - 1];
            --position;
        }

        values[position] = value;
    }
}

int main()
{
    int values[] = {29, 10, -3, 14, 10};
    const int size = sizeof(values) / sizeof(values[0]);

    insertionSort(values, size);

    std::cout << "Array after insertion sort:";
    for (int value : values)
    {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    return 0;
}
