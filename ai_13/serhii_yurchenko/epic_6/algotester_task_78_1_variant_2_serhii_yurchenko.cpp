#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

struct Array {
private:
    long long* data = new long long[1];
    int length = 0;
    int space = 1;

    void grow(int needed) {
        if (needed < space) return;
        int next = space;
        while (next <= needed) next *= 2;
        long long* fresh = new long long[next];
        for (int i = 0; i < length; ++i) fresh[i] = data[i];
        delete[] data;
        data = fresh;
        space = next;
    }

public:
    Array() = default;
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    ~Array() { delete[] data; }

    int size() const { return length; }
    int capacity() const { return space; }

    void insert(int index, int count) {
        grow(length + count);
        // Зсув справа наліво зберігає хвіст перед вставкою.
        for (int i = length - 1; i >= index; --i) data[i + count] = data[i];
        for (int i = 0; i < count; ++i) cin >> data[index + i];
        length += count;
    }

    void erase(int index, int count) {
        if (count > length - index) count = length - index;
        for (int i = index + count; i < length; ++i) data[i - count] = data[i];
        length -= count;
    }

    long long& operator[](int i) { return data[i]; }

    friend ostream& operator<<(ostream& out, const Array& a) {
        for (int i = 0; i < a.length; ++i) {
            if (i) out << ' ';
            out << a.data[i];
        }
        return out;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int queries;
    if (!(cin >> queries)) return 0;
    Array a;
    for (int i = 0; i < queries; ++i) {
        char command[16];
        int index, count;
        long long value;
        if (!(cin >> setw(sizeof command) >> command)) return 1;
        if (strcmp(command, "insert") == 0) {
            if (!(cin >> index >> count) || index < 0 || index > a.size() || count < 0) return 1;
            a.insert(index, count);
        } else if (strcmp(command, "erase") == 0) {
            if (!(cin >> index >> count) || index < 0 || count < 0) return 1;
            if (index < a.size()) a.erase(index, count);
        } else if (strcmp(command, "size") == 0) {
            cout << a.size() << '\n';
        } else if (strcmp(command, "capacity") == 0) {
            cout << a.capacity() << '\n';
        } else if (strcmp(command, "get") == 0) {
            if (!(cin >> index) || index < 0 || index >= a.size()) return 1;
            cout << a[index] << '\n';
        } else if (strcmp(command, "set") == 0) {
            if (!(cin >> index >> value) || index < 0 || index >= a.size()) return 1;
            a[index] = value;
        } else if (strcmp(command, "print") == 0) {
            cout << a << '\n';
        }
    }
}
