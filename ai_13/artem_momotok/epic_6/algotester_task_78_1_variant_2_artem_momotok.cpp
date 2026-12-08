/*
    Algotester Lab 78_1, Variant 2, Момоток Артем, ШІ-13
*/
#include <iostream>
#include <cstring>

using namespace std;

struct DynamicArray {
    long long* data;
    int length;
    int cap;

    DynamicArray() : data(new long long[1]), length(0), cap(1) {}
    ~DynamicArray() { delete[] data; }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    // ємність завжди залишається строго більшою за потрібну кількість 
    void reserveFor(int needed) {
        if (needed < cap) return;
        int newCap = cap;
        while (newCap <= needed) newCap *= 2;
        long long* newData = new long long[newCap];
        for (int i = 0; i < length; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
        cap = newCap;
    }

    int size() const { return length; }
    int capacity() const { return cap; }

    void insert(int index, const long long* src, int n) {
        if (index < 0) index = 0;
        if (index > length) index = length;
        if (n <= 0) return;
        reserveFor(length + n);
        for (int i = length - 1; i >= index; i--) data[i + n] = data[i];
        for (int i = 0; i < n; i++) data[index + i] = src[i];
        length += n;
    }

    void erase(int index, int n) {
        if (index < 0 || index >= length || n <= 0) return;
        if (n > length - index) n = length - index;
        for (int i = index + n; i < length; i++) data[i - n] = data[i];
        length -= n;
    }

    long long& operator[](int i) { return data[i]; }
    const long long& operator[](int i) const { return data[i]; }
};

ostream& operator<<(ostream& os, const DynamicArray& a) {
    for (int i = 0; i < a.length; i++) {
        if (i) os << ' ';
        os << a[i];
    }
    return os;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    DynamicArray arr;
    char cmd[16];

    while (q--) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            long long* tmp = new long long[n > 0 ? n : 1];
            for (int i = 0; i < n; i++) cin >> tmp[i];
            arr.insert(index, tmp, n);
            delete[] tmp;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << arr.size() << '\n';
        } else if (strcmp(cmd, "capacity") == 0) {
            cout << arr.capacity() << '\n';
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << '\n';
        } else if (strcmp(cmd, "set") == 0) {
            int index;
            long long value;
            cin >> index >> value;
            arr[index] = value;
        } else if (strcmp(cmd, "print") == 0) {
            cout << arr << '\n';
        }
    }
    return 0;
}