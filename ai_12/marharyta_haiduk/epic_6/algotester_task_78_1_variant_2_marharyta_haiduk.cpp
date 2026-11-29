/*
    Задача: Алготестер. Лабораторна робота №78. Варіант №2_1
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
#include <cstring>
using namespace std;
struct DynamicArray 
{
    int *numbers;
    int currentSize;
    int currentCapacity;
    void grow()
    {
        int newCapacity = currentCapacity * 2;
        int *newNumbers = new int[newCapacity];
        for (int i = 0; i < currentSize; i++)
        {
            newNumbers[i] = numbers[i];
        }
        delete[] numbers;
        numbers = newNumbers;
        currentCapacity = newCapacity;
    }
    DynamicArray()
    {
        currentCapacity = 1;
        currentSize = 0;
        numbers = new int[currentCapacity];
    }
    ~DynamicArray() 
    {
        delete[] numbers;
    }
    int size() 
    { 
        return currentSize;
    }
    int capacity()
    {
        return currentCapacity;
    }
    void insert(int index, const int *newNumbers, int count)
    {
        while (currentSize + count >= currentCapacity)
        {
            grow();
        }
        for (int i = currentSize - 1; i >= index; i--)
        {
            numbers[i + count] = numbers[i];
        }
        for (int i = 0; i < count; i++)
        {
            numbers[index + i] = newNumbers[i];
        }
        currentSize += count;
    }
    void erase(int index, int count)
    {
        for (int i = index + count; i < currentSize; i++)
        {
            numbers[i - count] = numbers[i];
        }
        currentSize = currentSize - count;
    }
    int& operator[](int index)
    {
        return numbers[index];
    }

};
ostream& operator<<(ostream& out, DynamicArray& array)
{
    for (int i = 0; i < array.size(); i++)
    {
        if (i > 0)
        {
            out << " ";
        }
        out << array[i];
    }
    return out;
}
void insertQuery(DynamicArray& array)
{
    int index;
    int count;
    cin >> index;
    cin >> count;
    int *newNumbers = new int[count];
    for (int i = 0; i < count; i++)
    {
        cin >> newNumbers[i];
    }
    array.insert(index, newNumbers, count);
    delete[] newNumbers;
}
void eraseQuery(DynamicArray& array)
{
    int index;
    int count;
    cin >> index;
    cin >> count;
    array.erase(index, count);
}
void sizeQuery(DynamicArray& array)
{
    cout << array.size() << "\n";
}
void capacityQuery(DynamicArray& array)
{
    cout << array.capacity() << "\n";
}
void getQuery(DynamicArray& array)
{
    int index;
    cin >> index;
    cout << array[index] << "\n";
}
void setQuery(DynamicArray& array)
{
    int index;
    int value;
    cin >> index;
    cin >> value;
    array[index] = value;
}
void printQuery(DynamicArray& array)
{
    cout << array << "\n";
}
int main() {
    int Q;
    cin >> Q;
    DynamicArray array;
    char command[20];
    for (int i = 0; i < Q; i++)
    {
        cin >> command;
        if (strcmp(command, "insert") == 0)
        {
            insertQuery(array);
        }
        else if(strcmp(command, "erase") == 0)
        {
            eraseQuery(array);
        }
        else if(strcmp(command, "size") == 0)
        {
            sizeQuery(array);
        }
        else if (strcmp(command, "capacity") == 0)
        {
            capacityQuery(array);
        }
        else if (strcmp(command, "get") == 0)
        {
            getQuery(array);
        }
        else if (strcmp(command, "set") == 0)
        {
            setQuery(array);
        }
        else if (strcmp(command, "print") == 0)
        {
            printQuery(array);
        }
    }
    return 0;
}