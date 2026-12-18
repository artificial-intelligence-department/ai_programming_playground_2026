/*Лабораторна 78, варіант 2. Задача: динамічний масив (реалізація через шаблон класу)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T *data;
    int size;
    int capacity;

    void reserve(int n) {
        int newCapacity = capacity;
        while (size + n >= newCapacity) {
            newCapacity = newCapacity * 2;
        }
        if (newCapacity == capacity) {
            return;
        }

        T *newData = new T[newCapacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicArray() {
        size = 0;
        capacity = 1;
        data = new T[capacity];
    }

    ~DynamicArray() {
        delete[] data;
    }

    void insert(int index, int n, T *arr) {
        reserve(n);

        for (int i = size - 1; i >= index; i--) {
            data[i + n] = data[i];
        }
        for (int i = 0; i < n; i++) {
            data[index + i] = arr[i];
        }
        size = size + n;
    }

    void erase(int index, int n) {
        for (int i = index; i + n < size; i++) {
            data[i] = data[i + n];
        }
        size = size - n;
    }

    int getSize() {
        return size;
    }

    int getCapacity() {
        return capacity;
    }

    T &operator[](int index) {
        return data[index];
    }

    friend ostream &operator<<(ostream &os, const DynamicArray &arr) {
        for (int i = 0; i < arr.size; i++) {
            if (i > 0) {
                os << " ";
            }
            os << arr.data[i];
        }
        return os;
    }
};

int main() {
    DynamicArray<int> arr;

    int q;
    cin >> q;

    for (int k = 0; k < q; k++) {
        char command[20];
        cin >> command;

        if (command[0] == 'i') {
            int index, n;
            cin >> index >> n;
            int *temp = new int[n];
            for (int i = 0; i < n; i++) {
                cin >> temp[i];
            }
            arr.insert(index, n, temp);
            delete[] temp;
        } else if (command[0] == 'e') {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        } else if (command[0] == 's' && command[1] == 'i') {
            cout << arr.getSize() << "\n";
        } else if (command[0] == 'c') {
            cout << arr.getCapacity() << "\n";
        } else if (command[0] == 'g') {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        } else if (command[0] == 's' && command[1] == 'e') {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        } else if (command[0] == 'p') {
            cout << arr << "\n";
        }
    }

    return 0;
}