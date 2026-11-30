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

// Створення динамічного масиву
void createArray(DynamicArray& arr) {
    arr.size = 0;
    arr.capacity = 1;
    arr.data = new int[arr.capacity];
}

// Збільшення місткості масиву
void resize(DynamicArray& arr, int newSize) {
    if (newSize >= arr.capacity) {
        while (arr.capacity <= newSize)
            arr.capacity *= 2;

        int* newData = new int[arr.capacity];

        for (int i = 0; i < arr.size; i++)
            newData[i] = arr.data[i];

        delete[] arr.data;
        arr.data = newData;
    }
}

// Вставка масиву на задану позицію
void insert(DynamicArray& arr, int index, int* values, int n) {
    if (n == 0) return;

    int newSize = arr.size + n;
    resize(arr, newSize);

    // Зсув елементів вправо
    for (int i = arr.size - 1; i >= index; i--)
        arr.data[i + n] = arr.data[i];

    // Запис нових елементів
    for (int i = 0; i < n; i++)
        arr.data[index + i] = values[i];

    arr.size = newSize;
}

// Видалення n елементів із заданої позиції
void erase(DynamicArray& arr, int index, int n) {
    for (int i = index; i < arr.size - n; i++)
        arr.data[i] = arr.data[i + n];

    arr.size -= n;
}

// Вивід масиву через пробіл
ostream& operator<<(ostream& os, const DynamicArray& arr) {
    for (int i = 0; i < arr.size; i++) {
        if (i > 0) os << " ";
        os << arr.data[i];
    }
    return os;
}

// Знищення масиву
void destroyArray(DynamicArray& arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}

int main() {
    DynamicArray arr;
    createArray(arr);

    int q; cin >> q;

    char cmd[16];
    bool prevCapacity = false;

    for (int t = 0; t < q; t++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;

            int* values = new int[n];
            for (int i = 0; i < n; i++)
                cin >> values[i];

            insert(arr, index, values, n);
            delete[] values;
            prevCapacity = false;

        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            erase(arr, index, n);
            prevCapacity = false;

        } else if (strcmp(cmd, "size") == 0) {
            if (prevCapacity)
                cout << "\n";
            cout << arr.size << "\n";
            prevCapacity = false;

        } else if (strcmp(cmd, "capacity") == 0) {
            cout << arr.capacity << "\n";
            prevCapacity = true;

        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
            prevCapacity = false;

        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
            prevCapacity = false;

        } else if (strcmp(cmd, "print") == 0) {
            cout << arr << "\n";
            prevCapacity = false;
        }
    }

    destroyArray(arr);
    return 0;
}