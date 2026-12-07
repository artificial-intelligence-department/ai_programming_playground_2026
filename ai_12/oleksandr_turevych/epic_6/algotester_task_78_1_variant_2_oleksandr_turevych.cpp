/*
 * Епік 6 - Algotester Lab 78 (Частина 1 - структура), Варіант 2
 * Реалізація динамічного масиву через struct (без STL).
 *
 * Автор: Туревич Олександр
 * Група: ШІ-12
 */

#include <iostream>
#include <cstring>

using namespace std;

struct DynamicArray {
    int* data;
    int sz;
    int cap;

    DynamicArray() {
        sz = 0;
        cap = 1;
        data = new int[cap];
    }

    ~DynamicArray() {
        delete[] data;
    }

    int size() const {
        return sz;
    }

    int capacity() const {
        return cap;
    }

    int& operator[](int index) {
        return data[index];
    }

    const int& operator[](int index) const {
        return data[index];
    }

    void insert(int index, int n, const int* values) {
        int newSize = sz + n;

        if (newSize >= cap) {
            int newCap = cap;
            while (newCap <= newSize) {
                newCap = newCap * 2;
            }

            int* newData = new int[newCap];

            for (int i = 0; i < index; i++) {
                newData[i] = data[i];
            }
            for (int i = 0; i < n; i++) {
                newData[index + i] = values[i];
            }
            for (int i = index; i < sz; i++) {
                newData[i + n] = data[i];
            }

            delete[] data;
            data = newData;
            cap = newCap;
        } else {
            for (int i = sz - 1; i >= index; i--) {
                data[i + n] = data[i];
            }
            for (int i = 0; i < n; i++) {
                data[index + i] = values[i];
            }
        }

        sz = newSize;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < sz; i++) {
            data[i - n] = data[i];
        }
        sz = sz - n;
    }
};

ostream& operator<<(ostream& os, const DynamicArray& arr) {
    for (int i = 0; i < arr.size(); i++) {
        if (i > 0) {
            os << " ";
        }
        os << arr[i];
    }
    return os;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;

    DynamicArray arr;
    char cmd[20];

    for (int i = 0; i < q; i++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int* values = new int[n];
            for (int j = 0; j < n; j++) {
                cin >> values[j];
            }
            arr.insert(index, n, values);
            delete[] values;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << arr.size() << "\n";
        } else if (strcmp(cmd, "capacity") == 0) {
            cout << arr.capacity() << "\n";
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        } else if (strcmp(cmd, "print") == 0) {
            cout << arr << "\n";
        }
    }

    return 0;
}
