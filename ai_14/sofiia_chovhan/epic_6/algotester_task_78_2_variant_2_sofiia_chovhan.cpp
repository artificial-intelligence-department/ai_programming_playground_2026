/*Algotester Lab 78 V 2(1)
Sofiia Chovhan*/

#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int length;
    int cap;

    void grow(int required) {
        if (required < cap)
            return;

        while (required >= cap)
            cap *= 2;

        T* newData = new T[cap];

        for (int i = 0; i < length; i++)
            newData[i] = data[i];

        delete[] data;
        data = newData;
    }

public:
    DynamicArray() {
        length = 0;
        cap = 1;
        data = new T[cap];
    }

    ~DynamicArray() {
        delete[] data;
    }

    void insert(int index, int n, const T* values) {
        grow(length + n);

        for (int i = length - 1; i >= index; i--)
            data[i + n] = data[i];

        for (int i = 0; i < n; i++)
            data[index + i] = values[i];

        length += n;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < length; i++)
            data[i - n] = data[i];

        length -= n;
    }

    int size() const {
        return length;
    }

    int capacity() const {
        return cap;
    }

    T& operator[](int index) {
        return data[index];
    }

    friend ostream& operator<<(ostream& out, const DynamicArray& arr) {
        for (int i = 0; i < arr.length; i++) {
            if (i > 0)
                out << ' ';

            out << arr.data[i];
        }

        return out;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DynamicArray<int> arr;

    int Q;
    cin >> Q;

    for (int i = 0; i < Q; i++) {
        char command[16];
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index, n;
            cin >> index >> n;

            int* values = new int[n];

            for (int j = 0; j < n; j++)
                cin >> values[j];

            arr.insert(index, n, values);
            delete[] values;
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