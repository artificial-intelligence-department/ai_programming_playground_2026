/*Алготестер Lab 78 (2) варіант 2 - "Динамічний масив" (шаблон класу)
Максімко Павло - СШІ-13*/

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamicArray {
private:
    T *data;
    int count;
    int reserved;

    void reserve(int new_capacity) {
        T *new_data = new T[new_capacity];
        for (int i = 0; i < count; i++) new_data[i] = data[i];
        delete[] data;
        data = new_data;
        reserved = new_capacity;
    }

public:
    DynamicArray() {
        data = new T[1];
        count = 0;
        reserved = 1;
    }

    DynamicArray(const DynamicArray &other) = delete;
    DynamicArray &operator=(const DynamicArray &other) = delete;

    void insert(int index, const T *values, int n) {
        int new_capacity = reserved;
        while (count + n >= new_capacity) new_capacity *= 2;
        if (new_capacity != reserved) reserve(new_capacity);

        for (int i = count - 1; i >= index; i--) data[i + n] = data[i];
        for (int i = 0; i < n; i++) data[index + i] = values[i];
        count += n;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < count; i++) data[i - n] = data[i];
        count -= n;
    }

    int size() const { return count; }
    int capacity() const { return reserved; }

    T &operator[](int index) { return data[index]; }
    const T &operator[](int index) const { return data[index]; }

    ~DynamicArray() { delete[] data; } 
};

template <typename T>
ostream& operator<<(ostream &out, const DynamicArray<T> &a) {
    for (int i = 0; i < a.size(); i++) {
        out << a[i];
        if (i < a.size() - 1) out << " ";
    }
    return out;
}

int main()
{
    DynamicArray<int> a;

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
            a.insert(index, values, n);
            delete[] values;
        }
        else if(strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            a.erase(index, n);
        }
        else if(strcmp(command, "size") == 0)
        {
            cout << a.size() << endl;
        }
        else if(strcmp(command, "capacity") == 0)
        {
            cout << a.capacity() << endl;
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

    return 0; 
}
