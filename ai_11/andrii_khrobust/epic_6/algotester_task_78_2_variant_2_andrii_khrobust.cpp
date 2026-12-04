#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;
    int capacity;
public:
    DynamicArray() {
        size = 0;
        capacity = 1;
        data = new T[capacity];
    }

    void insert(int index, int n, T* values) {
        if (size + n >= capacity) {
            while (size + n >= capacity) {
                capacity *= 2;
            }
            T* newData = new T[capacity];
            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
            newData = nullptr;
        }
        for (int i = size - 1; i >= index; i--) {
            data[i + n] = data[i];
        }
        for (int i = 0; i < n; i++) {
            data[index + i] = values[i];
        }
        size += n;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < size; i++) {
            data[i - n] = data[i];
        }
        size -= n;
    }

    int getSize() {
        return size;
    }

    int getCapacity() {
        return capacity;
    }

    T& operator[](int index) {
        return data[index];
    }

    T get(int index) {
        return (*this)[index];
    }

    void set(int index, T value) {
        (*this)[index] = value;
    }

    friend ostream& operator<<(ostream& out, const DynamicArray<T>& arr) {
        for (int i = 0; i < arr.size; i++) {
            if (i > 0) {
                out << " ";
            }
            out << arr.data[i];
        }
        return out;
    }
    ~DynamicArray() {
        delete[] data;
        data = nullptr;
    }
};

int main() {
    DynamicArray<int> arr;
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        char command[20];
        cin >> command;
        if (strcmp(command, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int* values = new int[n];

            for (int j = 0; j < n; j++) {
                cin >> values[j];
            }
            arr.insert(index, n, values);

            delete[] values;
        }
        else if (strcmp(command, "erase") == 0) {
            int index, n;
            cin >> index >> n;

            arr.erase(index, n);
        }
        else if (strcmp(command, "size") == 0) {
            cout << arr.getSize() << endl;
        }
        else if (strcmp(command, "capacity") == 0) {
            cout << arr.getCapacity() << endl;
        }
        else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << arr.get(index) << endl;
        }
        else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr.set(index, value);
        }
        else if (strcmp(command, "print") == 0) {
            cout << arr << endl;
        }
    }

    return 0;
}