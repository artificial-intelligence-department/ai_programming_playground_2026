#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;
    int capacity;

    // Збільшення місткості масиву
    void resize(int newSize) {
        if (newSize >= capacity) {
            while (capacity <= newSize)
                capacity *= 2;

            T* newData = new T[capacity];

            for (int i = 0; i < size; i++)
                newData[i] = data[i];

            delete[] data;
            data = newData;
        }
    }

public:
    // Створення динамічного масиву
    DynamicArray() : size(0), capacity(1) {
        data = new T[capacity];
    }

    // Знищення масиву
    ~DynamicArray() {
        delete[] data;
    }

    // Забороняємо копіювання, щоб уникнути подвійного delete
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    // Вставка масиву на задану позицію
    void insert(int index, const T* values, int n) {
        if (n == 0) return;

        int newSize = size + n;
        resize(newSize);

        // Зсув елементів вправо
        for (int i = size - 1; i >= index; i--)
            data[i + n] = data[i];

        // Запис нових елементів
        for (int i = 0; i < n; i++)
            data[index + i] = values[i];

        size = newSize;
    }

    // Видалення n елементів із заданої позиції
    void erase(int index, int n) {
        for (int i = index; i < size - n; i++)
            data[i] = data[i + n];

        size -= n;
    }

    // Вивід масиву через пробіл
    friend ostream& operator<<(ostream& os, const DynamicArray& arr) {
        for (int i = 0; i < arr.size; i++) {
            if (i > 0) os << " ";
            os << arr.data[i];
        }
        return os;
    }
};

int main() {
    DynamicArray<int> arr;

    int q;
    cin >> q;

    char cmd[16];
    bool prevCapacity = false;

    for (int t = 0; t < q; t++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;

            int* values = new int[n];
            for (int i = 0; i < n; i++)
                cin >> values[i];

            arr.insert(index, values, n);
            delete[] values;
            prevCapacity = false;

        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
            prevCapacity = false;

        } else if (strcmp(cmd, "size") == 0) {
            if (prevCapacity)
                cout << "\n";
            cout << arr.getSize() << "\n";
            prevCapacity = false;

        } else if (strcmp(cmd, "capacity") == 0) {
            cout << arr.getCapacity() << "\n";
            prevCapacity = true;

        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
            prevCapacity = false;

        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
            prevCapacity = false;

        } else if (strcmp(cmd, "print") == 0) {
            cout << arr << "\n";
            prevCapacity = false;
        }
    }

    return 0;  // деструктор сам звільнить пам'ять
}