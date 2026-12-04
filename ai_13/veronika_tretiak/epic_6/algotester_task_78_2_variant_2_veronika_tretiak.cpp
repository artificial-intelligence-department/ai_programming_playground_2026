/*
Задача: Лабораторна робота Algotester №78, 2
Автор: Вероніка Третяк
Варіант: №2
*/
#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamicArr;

template <typename T>
ostream& operator<<(ostream& out, const DynamicArr<T>& arr);

template <typename T>
class DynamicArr {
private:
    T* data;
    int currentSize;
    int currentCapacity;

    void resizeArr() {
        int newCapacity = currentCapacity * 2;

        T* newData = new T[newCapacity];

        for (int i = 0; i < currentSize; i++) {
            newData[i] = data[i];
        }

        delete[] data;

        data = newData;
        currentCapacity = newCapacity;
    }

public:
    DynamicArr() {
    data = new T[1];
    currentSize = 0;
    currentCapacity = 1;
    }

    ~DynamicArr() {
        delete[] data;
    }

    void insert(int index, int n) {
        while (currentSize + n >= currentCapacity) {
            resizeArr();
        }

        for (int i = currentSize - 1; i >= index; i--) {
            data[i + n] = data[i];
        }

        for (int i = 0; i < n; i++) {
            cin >> data[index + i];
        }

        currentSize += n;
    }

    void erase(int index, int n) {
        for (int i = index; i < currentSize - n; i++) {
            data[i] = data[i + n];
        }

        currentSize -= n;
    }

    int size() const {
        return currentSize;
    }

    int capacity() const {
        return currentCapacity;
    }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    friend ostream& operator<< <T>(ostream& out, const DynamicArr<T>& arr);
};

template <typename T>
ostream& operator<<(ostream& out, const DynamicArr<T>& arr) {
    for (int i = 0; i < arr.currentSize; i++) {
        if (i > 0) {
            out << " ";
        }

        out << arr.data[i];
    }

    return out;
}

int main() {
    int Q;
    cin >> Q;

    DynamicArr<int> arr;

    for (int q = 0; q < Q; q++) {
        char command[20];
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            arr.insert(index, n);
        }
        else if (strcmp(command, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        }
        else if (strcmp(command, "size") == 0) {
            cout << arr.size() << '\n';
        }
        else if (strcmp(command, "capacity") == 0) {
            cout << arr.capacity() << '\n';
        }
        else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << '\n';
        }
        else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        }
        else if (strcmp(command, "print") == 0) {
            cout << arr << '\n';
        }
    }

    return 0;
}
