/*
Назва: алготестер 78 
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>

using namespace std;

bool isEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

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

    void insert(int index, int count, const int* values) {
        if (count <= 0) return;

        int new_sz = sz + count;

        // Виправлено: >= замість >, щоб при new_sz == cap пам'ять теж подвоювалась
        if (new_sz >= cap) {
            while (cap <= new_sz) {
                cap *= 2;
            }

            int* new_data = new int[cap];

            for (int i = 0; i < index; i++) {
                new_data[i] = data[i];
            }
            for (int i = 0; i < count; i++) {
                new_data[index + i] = values[i];
            }
            for (int i = index; i < sz; i++) {
                new_data[i + count] = data[i];
            }

            delete[] data;
            data = new_data;
        } else {
            for (int i = sz - 1; i >= index; i--) {
                data[i + count] = data[i];
            }
            for (int i = 0; i < count; i++) {
                data[index + i] = values[i];
            }
        }

        sz = new_sz;
    }

    void erase(int index, int count) {
        for (int i = index + count; i < sz; i++) {
            data[i - count] = data[i];
        }
        sz -= count;
    }
};

ostream& operator<<(ostream& out, const DynamicArray& arr) {
    for (int i = 0; i < arr.size(); i++) {
        if (i > 0) out << ' ';
        out << arr[i];
    }
    return out;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int q;
    if (!(cin >> q)) return 0;

    DynamicArray arr;
    char cmd[20];

    for (int step = 0; step < q; step++) {
        cin >> cmd;

        if (isEqual(cmd, "insert")) {
            int index, count;
            cin >> index >> count;

            int* temp = (count > 0) ? new int[count] : 0;
            for (int i = 0; i < count; i++) {
                cin >> temp[i];
            }

            arr.insert(index, count, temp);
            delete[] temp;
        } else if (isEqual(cmd, "erase")) {
            int index, count;
            cin >> index >> count;
            arr.erase(index, count);
        } else if (isEqual(cmd, "size")) {
            cout << arr.size() << '\n';
        } else if (isEqual(cmd, "capacity")) {
            cout << arr.capacity() << '\n';
        } else if (isEqual(cmd, "get")) {
            int index;
            cin >> index;
            cout << arr[index] << '\n';
        } else if (isEqual(cmd, "set")) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        } else if (isEqual(cmd, "print")) {
            cout << arr << '\n';
        }
    }

    return 0;
}