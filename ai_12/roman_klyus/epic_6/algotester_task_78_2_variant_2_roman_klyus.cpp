#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T *data;
    int size;
    int capacity;

public:
    DynamicArray() {
        data = new T[1];
        size = 0;
        capacity = 1;
    }

    ~DynamicArray() {
        delete[] data;
    }

    int get_size() { return size; }
    int get_capacity() { return capacity; }

    T &operator[](int index) {
        return data[index];
    }

    void insert(int index, T *values, int count) {
        if (count == 0) return;

        if (size + count >= capacity) {
            while (capacity <= size + count) capacity *= 2;
            T *new_data = new T[capacity];
            for (int i {0}; i < size; i++) new_data[i] = data[i];
            delete[] data;
            data = new_data;
        }

        for (int i {size - 1}; i >= index; i--) data[i + count] = data[i];
        for (int i {0}; i < count; i++) data[index + i] = values[i];
        size += count;
    }

    void erase(int index, int count) {
        for (int i {index + count}; i < size; i++) data[i - count] = data[i];
        size -= count;
    }

    friend ostream &operator<<(ostream &out, DynamicArray &array) {
        for (int i {0}; i < array.size; i++) {
            if (i > 0) out << ' ';
            out << array.data[i];
        }
        return out;
    }
};

int main() {
    DynamicArray<int> array;
    int q;
    cin >> q;
    while (q--) {
        char command[16];
        cin >> command;
        if (!strcmp(command, "insert")) {
            int index, count;
            cin >> index >> count;
            int *values = new int[count];
            for (int i {0}; i < count; i++) cin >> values[i];
            array.insert(index, values, count);
            delete[] values;
        } else if (!strcmp(command, "erase")) {
            int index, count;
            cin >> index >> count;
            array.erase(index, count);
        } else if (!strcmp(command, "size")) {
            cout << array.get_size() << endl;
        } else if (!strcmp(command, "capacity")) {
            cout << array.get_capacity() << endl;
        } else if (!strcmp(command, "get")) {
            int index;
            cin >> index;
            cout << array[index] << endl;
        } else if (!strcmp(command, "set")) {
            int index, value;
            cin >> index >> value;
            array[index] = value;
        } else if (!strcmp(command, "print")) {
            cout << array << endl;
        }
    }
}