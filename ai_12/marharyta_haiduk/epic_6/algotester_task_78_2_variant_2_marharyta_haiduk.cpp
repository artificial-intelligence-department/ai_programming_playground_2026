/*
    Задача: Алготестер. Лабораторна робота №78. Варіант №2_2
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
#include <cstring>
using namespace std;
template <typename T>
class DynamicArray 
{
private:
    T* numbers;
    int currentSize;
    int currentCapacity;
    void grow()
    {
        int newCapacity = currentCapacity * 2;
        T* newNumbers = new T[newCapacity];
        for (int i = 0; i < currentSize; i++)
        {
            newNumbers[i] = numbers[i];
        }
        delete[] numbers;
        numbers = newNumbers;
        currentCapacity = newCapacity;
    }
public:
    DynamicArray()
    {
        currentCapacity = 1;
        currentSize = 0;
        numbers = new T[currentCapacity];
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
    void insert(int index, const T* newNumbers, int count)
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
    T& operator[](int index)
    {
        return numbers[index];
    }

};
template <typename T>
ostream& operator<<(ostream& out, DynamicArray<T>& array)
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
void insertQuery(DynamicArray<int>& array)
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
void eraseQuery(DynamicArray<int>& array)
{
    int index;
    int count;
    cin >> index;
    cin >> count;
    array.erase(index, count);
}
void sizeQuery(DynamicArray<int>& array)
{
    cout << array.size() << "\n";
}
void capacityQuery(DynamicArray<int>& array)
{
    cout << array.capacity() << "\n";
}
void getQuery(DynamicArray<int>& array)
{
    int index;
    cin >> index;
    cout << array[index] << "\n";
}
void setQuery(DynamicArray<int>& array)
{
    int index;
    int value;
    cin >> index;
    cin >> value;
    array[index] = value;
}
void printQuery(DynamicArray<int>& array)
{
    cout << array << "\n";
}
int main() {
    int Q;
    cin >> Q;
    DynamicArray<int> array;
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