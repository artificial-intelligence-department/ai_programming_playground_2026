#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamicArray {
public:
    T* data = new T[1];
    int length = 0;
    int cap = 1;

    int size() { return length; }
    int capacity() { return cap; }

    void reserveFor(int needed) {
        if (needed < cap) {
            return;
        }
        int newCap = cap;
        while (newCap <= needed) {
            newCap *= 2;
        }

        T* newData = new T[newCap];
        for (int i = 0; i < length; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

    void insert(int index, const T* arr, int n) {
        reserveFor(length + n);

        for (int i = length - 1; i >= index; i--) {
            data[i + n] = data[i];
        }
        for (int i = 0; i < n; i++) {
            data[index + i] = arr[i];
        }
        length += n;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < length; i++) {
            data[i - n] = data[i];
        }
        length -= n;
    }

    T& operator[](int index) { return data[index]; }

    const T& operator[](int index) const { return data[index]; }

    friend ostream& operator<<(ostream& os, const DynamicArray& a) {
        for (int i = 0; i < a.length; i++) {
            if (i > 0) {
                os << ' ';
            }
            os << a.data[i];
        }
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) {
        return 0;
    }

    DynamicArray<int> arr;
    char cmd[16];

    while (q--) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int* tmp = new int[n + 1];
            for (int i = 0; i < n; i++) {
                cin >> tmp[i];
            }
            arr.insert(index, tmp, n);
            delete[] tmp;
        }
        else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        }
        else if (strcmp(cmd, "size") == 0) {
            cout << arr.size() << "\n";
        }
        else if (strcmp(cmd, "capacity") == 0) {
            cout << arr.capacity() << "\n";
        }
        else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        }
        else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        }
        else if (strcmp(cmd, "print") == 0) {
            cout << arr << "\n";
        }
    }

    return 0;
}