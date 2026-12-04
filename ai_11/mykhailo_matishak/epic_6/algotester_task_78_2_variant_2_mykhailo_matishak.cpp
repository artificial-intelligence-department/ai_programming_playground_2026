/*Algotester Lab 78, варіант 2. Задача: динамічний масив (реалізація без структури)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
using namespace std;

void reserve(int *&data, int size, int &capacity, int n) {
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

void insertElements(int *&data, int &size, int &capacity, int index, int n, int *arr) {
    reserve(data, size, capacity, n);

    for (int i = size - 1; i >= index; i--) {
        data[i + n] = data[i];
    }
    for (int i = 0; i < n; i++) {
        data[index + i] = arr[i];
    }
    size = size + n;
}

void eraseElements(int *data, int &size, int index, int n) {
    for (int i = index; i + n < size; i++) {
        data[i] = data[i + n];
    }
    size = size - n;
}

int getElement(int *data, int index) {
    return data[index];
}

void setElement(int *data, int index, int value) {
    data[index] = value;
}

void printArray(int *data, int size) {
    for (int i = 0; i < size; i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << data[i];
    }
    cout << "\n";
}

int main() {
    int size = 0;
    int capacity = 1;
    int *data = new int[capacity];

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
            insertElements(data, size, capacity, index, n, temp);
            delete[] temp;
        } else if (command[0] == 'e') {
            int index, n;
            cin >> index >> n;
            eraseElements(data, size, index, n);
        } else if (command[0] == 's' && command[1] == 'i') {
            cout << size << "\n";
        } else if (command[0] == 'c') {
            cout << capacity << "\n";
        } else if (command[0] == 'g') {
            int index;
            cin >> index;
            cout << getElement(data, index) << "\n";
        } else if (command[0] == 's' && command[1] == 'e') {
            int index, value;
            cin >> index >> value;
            setElement(data, index, value);
        } else if (command[0] == 'p') {
            printArray(data, size);
        }
    }

    delete[] data;
    return 0;
}
