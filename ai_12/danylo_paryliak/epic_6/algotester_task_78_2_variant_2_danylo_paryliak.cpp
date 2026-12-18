#include <iostream>
#include <string>

using namespace std;

struct DynamicArr {
    int* data;
    int sz;
    int cap;

    DynamicArr() {
        sz = 0;
        cap = 1;
        data = new int[cap];
    }

    ~DynamicArr() {
        delete[] data;
    }

    int size() {
        return sz;
    }

    int capacity() {
        return cap;
    }

    int& operator[](int index) {
        return data[index];
    }

    void erase(int index, int count) {
        for (int i = index; i < sz - count; i++) {
            data[i] = data[i + count];
        }
        sz -= count;
    }

    void insert(int index, int count, const int* values) {
        int new_size = sz + count;
        int new_cap = cap;
        while (new_cap <= new_size) {
            new_cap *= 2;
        }

        int* next = new int[new_cap];

        for (int i = 0; i < index; i++) {
            next[i] = data[i];
        }
        for (int i = 0; i < count; i++) {
            next[index + i] = values[i];
        }
        for (int i = index; i < sz; i++) {
            next[i + count] = data[i];
        }

        delete[] data;
        data = next;
        cap = new_cap;
        sz = new_size;
    }
};

ostream& operator<<(ostream& out, const DynamicArr& arr) {
    for (int i = 0; i < arr.sz; i++) {
        if (i > 0) out << ' ';
        out << arr.data[i];
    }
    return out;
}

int main() {
    DynamicArr arr;
    int q;
    cin >> q;

    while (q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int idx, n;
            cin >> idx >> n;
            int* buf = new int[n];
            for (int i = 0; i < n; i++) cin >> buf[i];
            arr.insert(idx, n, buf);
            delete[] buf;
        } else if (cmd == "erase") {
            int idx, n;
            cin >> idx >> n;
            arr.erase(idx, n);
        } else if (cmd == "size") {
            cout << arr.size() << '\n';
        } else if (cmd == "capacity") {
            cout << arr.capacity() << '\n';
        } else if (cmd == "get") {
            int idx;
            cin >> idx;
            cout << arr[idx] << '\n';
        } else if (cmd == "set") {
            int idx, val;
            cin >> idx >> val;
            arr[idx] = val;
        } else if (cmd == "print") {
            cout << arr << '\n';
        }
    }

    return 0;
}