/*Алготестер Lab 78 (1) варіант 2 - "Динамічний масив" (своя структура)
Максімко Павло - СШІ-13*/

#include <iostream>
#include <cstring>

using namespace std;

struct DynamicArray
{
    int *data;    
    int size;     
    int capacity; 

    int& operator[](int index);
    const int& operator[](int index) const;
};

int& DynamicArray::operator[](int index)
{
    return data[index];
}

const int& DynamicArray::operator[](int index) const
{
    return data[index];
}

ostream& operator<<(ostream &out, const DynamicArray &a)
{
    for(int i = 0; i < a.size; i++)
    {
        out << a[i];
        if(i < a.size - 1) out << " ";
    }
    return out;
}

void arrayInitialization(DynamicArray &a);
void reserve(DynamicArray &a, int new_capacity);
void insert(DynamicArray &a, int index, const int *values, int n);
void erase(DynamicArray &a, int index, int n);
void arrayClear(DynamicArray &a);

int main()
{
    DynamicArray a;
    arrayInitialization(a);

    int Q;
    cin >> Q;
    char command[16];
    for(int i = 0; i < Q; i++)
    {
        cin >> command;
        if(strcmp(command, "insert") == 0)
        {
            int index, n;
            cin >> index >> n;
            int *values = new int[n];
            for(int j = 0; j < n; j++)
            {
                cin >> values[j];
            }
            insert(a, index, values, n);
            delete[] values;
        }
        else if(strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            erase(a, index, n);
        }
        else if(strcmp(command, "size") == 0)
        {
            cout << a.size << endl;
        }
        else if(strcmp(command, "capacity") == 0)
        {
            cout << a.capacity << endl;
        }
        else if(strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;
            cout << a[index] << endl;
        }
        else if(strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;
            a[index] = value;
        }
        else if(strcmp(command, "print") == 0)
        {
            cout << a << endl;
        }
    }

    arrayClear(a);
    return 0;
}

void arrayInitialization(DynamicArray &a)
{
    a.size = 0;
    a.capacity = 1;
    a.data = new int[a.capacity];
}

void reserve(DynamicArray &a, int new_capacity)
{
    int *new_data = new int[new_capacity];
    for(int i = 0; i < a.size; i++)
    {
        new_data[i] = a.data[i];
    }
    delete[] a.data;
    a.data = new_data;
    a.capacity = new_capacity;
}

void insert(DynamicArray &a, int index, const int *values, int n)
{
    int new_capacity = a.capacity;
    while(a.size + n >= new_capacity) new_capacity *= 2;
    if(new_capacity != a.capacity) reserve(a, new_capacity);

    for(int i = a.size - 1; i >= index; i--)
    {
        a.data[i + n] = a.data[i];
    }
    for(int i = 0; i < n; i++)
    {
        a.data[index + i] = values[i];
    }
    a.size += n;
}

void erase(DynamicArray &a, int index, int n)
{
    for(int i = index + n; i < a.size; i++)
    {
        a.data[i - n] = a.data[i];
    }
    a.size -= n;
}

void arrayClear(DynamicArray &a)
{
    delete[] a.data;
    a.data = nullptr;
    a.size = 0;
    a.capacity = 0;
}
