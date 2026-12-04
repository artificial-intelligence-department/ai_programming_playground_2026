#include <iostream>
#include <cstring>
using namespace std;

struct DynamicArray {
    int* data;
    int size;
    int capacity;

    int& operator[](int index) {
        return data[index];
    }
};

void insert(DynamicArray& arr, int index, int n, int* values) {
    if (arr.size + n >= arr.capacity) {
        while (arr.size + n >= arr.capacity) {
            arr.capacity *= 2;
        }
        int* newData = new int[arr.capacity];
        for (int i = 0; i < arr.size; i++) {
            newData[i] = arr.data[i];
        }
        delete[] arr.data;
        arr.data = newData;
        newData = nullptr;
    }
    for (int i = arr.size - 1; i >= index; i--) {
        arr.data[i + n] = arr.data[i];
    }
    for (int i = 0; i < n; i++) {
        arr.data[index + i] = values[i];
    }
    arr.size += n;
}

void erase(DynamicArray& arr, int index, int n) {
    for (int i = index + n; i < arr.size; i++) {
        arr.data[i - n] = arr.data[i];
    }
    arr.size -= n;
}

int size(DynamicArray& arr) {
    return arr.size;
}

int capacity(DynamicArray& arr) {
    return arr.capacity;
}

int get(DynamicArray& arr, int index) {
    return arr[index];
}

void set(DynamicArray& arr, int index, int value) {
    arr[index] = value;
}

ostream& operator<<(ostream& out, const DynamicArray& arr) {
    for (int i = 0; i < arr.size; i++) {
        if (i > 0) {
            out << " ";
        }
        out << arr.data[i];
    }
    return out;
}

int main() {
    DynamicArray arr;

    arr.size = 0;
    arr.capacity = 1;
    arr.data = new int[arr.capacity];
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        char command[20];
        cin >> command;
        if (strcmp(command, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int* values = new int[n];
            for (int j = 0; j < n; j++) {
                cin >> values[j];
            }
            insert(arr, index, n, values);

            delete[] values;
        }
        else if (strcmp(command, "erase") == 0) {
            int index, n;
            cin >> index >> n;

            erase(arr, index, n);
        }
        else if (strcmp(command, "size") == 0) {
            cout << size(arr) << endl;
        }
        else if (strcmp(command, "capacity") == 0) {
            cout << capacity(arr) << endl;
        }
        else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;

            cout << get(arr, index) << endl;
        }
        else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;

            set(arr, index, value);
        }
        else if (strcmp(command, "print") == 0) {
            cout << arr << endl;
        }
    }

    delete[] arr.data;
    arr.data = nullptr;

    return 0;
}