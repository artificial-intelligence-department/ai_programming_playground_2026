#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class dynamicArray {
public:
     int capacity = 1;
     int size = 0;
     T* data = new T[capacity];

    T& operator[](int index) {
        return data[index];
    }

    ~dynamicArray() {
        delete[] data;
    }

    void erase(int index, int count) {
        for (int i = index; i + count < size; i++) {
            data[i] = data[i + count];
        }
        size -= count;
    }

    void insert(int index, int count) {
        int newSize = size + count;
        int newCapacity = capacity;

        while (newSize >= newCapacity) {
            newCapacity *= 2;
        }

        if (capacity != newCapacity) {
            T* newData = new T[newCapacity];

            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }

        for (int i = size - 1; i >= index; i--) {
            data[i + count] = data[i];
        }

        for (int i = 0; i < count; i++) {
            cin >> data[index + i];
        }

        size = newSize;
    }

    friend ostream& operator<<(ostream& out, const dynamicArray& arr) {
        for (int i = 0; i < arr.size; i++) {
            if (i > 0) {
                out << ' ';
            }
            out << arr.data[i];
        }
        return out;
    }
};

int main() {

    dynamicArray<int> arr;
    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        char command[16];
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index, count;
            cin >> index >> count;
            arr.insert(index, count);
        } else if (strcmp(command, "erase") == 0) {
            int index, count;
            cin >> index >> count;
            arr.erase(index, count);
        } else if (strcmp(command, "size") == 0) {
            cout << arr.size << '\n';
        } else if (strcmp(command, "capacity") == 0) {
            cout << arr.capacity << '\n';
        } else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << '\n';
        } else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        } else if (strcmp(command, "print") == 0) {
            cout << arr << '\n';
        }
    }

    return 0;
}