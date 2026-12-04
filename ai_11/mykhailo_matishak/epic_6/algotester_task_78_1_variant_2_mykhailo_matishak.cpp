/*Algotester Lab 78, варіант 2. Задача: динамічний масив (реалізація через структуру)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
using namespace std;

struct DynamicArray {
    int *data;
    int size;
    int capacity;

    DynamicArray() {
        size = 0;
        capacity = 1;
        data = new int[capacity];
    }

    ~DynamicArray() {
        delete[] data;
    }

    void reserve(int n) {
        int newCapacity = capacity;
        while (size + n >= newCapacity) {
            newCapacity = newCapacity * 2;
        }
        if (newCapacity == capacity) {
            return;
        }

        int *newData = new int[newCapacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    void insert(int index, int n, int *arr) {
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

    int &operator[](int index) {
        return data[index];
    }
};

ostream &operator<<(ostream &os, const DynamicArray &arr) {
    for (int i = 0; i < arr.size; i++) {
        if (i > 0) {
            os << " ";
        }
        os << arr.data[i];
    }
    return os;
}

int main() {
    DynamicArray arr;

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
            cout << arr.size << "\n";
        } else if (command[0] == 'c') {
            cout << arr.capacity << "\n";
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
