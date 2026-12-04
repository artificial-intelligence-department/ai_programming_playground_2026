/*
    Задача: Алготестер 78 лаба варіант 2(2)
    Автор: Лисенко Катерина
    Група: ШІ-12
*/
#include <iostream>
#include <string>

using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int sz;
    int cap;

    void reserve(int min_cap) {
        if (cap > min_cap) return;
        int new_cap = cap;
        while (new_cap <= min_cap) {
            new_cap *= 2;
        }
        T* new_data = new T[new_cap];
        for (int i = 0; i < sz; i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        cap = new_cap;
    }

public:
    DynamicArray() : data(new T[1]), sz(0), cap(1) {}

    ~DynamicArray() {
        delete[] data;
    }

    void insert(int index, int n, const T* arr) {
        reserve(sz + n);
        for (int i = sz - 1; i >= index; i--) {
            data[i + n] = data[i];
        }
        for (int i = 0; i < n; i++) {
            data[index + i] = arr[i];
        }
        sz += n;
    }

    void erase(int index, int n) {
        for (int i = index; i + n < sz; i++) {
            data[i] = data[i + n];
        }
        sz -= n;
    }

    int size() const { return sz; }
    int capacity() const { return cap; }

    T& operator[](int index) {
        return data[index];
    }

    friend ostream& operator<<(ostream& os, const DynamicArray<T>& arr) {
        for (int i = 0; i < arr.sz; i++) {
            os << arr.data[i] << (i + 1 < arr.sz ? " " : "");
        }
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;

    DynamicArray<int> arr;

    while (q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int index, n;
            cin >> index >> n;
            int* temp = new int[n];
            for (int i = 0; i < n; i++) {
                cin >> temp[i];
            }
            arr.insert(index, n, temp);
            delete[] temp;
        } else if (cmd == "erase") {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        } else if (cmd == "size") {
            cout << arr.size() << "\n";
        } else if (cmd == "capacity") {
            cout << arr.capacity() << "\n";
        } else if (cmd == "get") {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        } else if (cmd == "set") {
            int index, val;
            cin >> index >> val;
            arr[index] = val;
        } else if (cmd == "print") {
            cout << arr << "\n";
        }
    }

    return 0;
}