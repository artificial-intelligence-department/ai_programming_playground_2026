// Алготестер 78 лабораторна, варіант 1
// Поліщук Вероніка

#include <iostream>
#include <cstring>

using namespace std;

// Динамічний масив, який сам збільшує свою місткість
struct DynamicArray {
    int size = 0;       // Кількість елементів у масиві
    int capacity = 1;   // Місткість (скільки елементів влізе без перевиділення пам'яті)
    int* data = new int[capacity];

    ~DynamicArray() {
        delete[] data;
    }

    int& operator[](int index) {
        return data[index];
    }

    // Вставка count елементів (зчитуються з вводу) починаючи з позиції index
    void insert(int index, int count) {
        if (count == 0) {
            return;
        }

        int newSize = size + count;

        // Якщо місткості не вистачає, подвоюємо її й копіюємо дані в новий масив
        if (newSize >= capacity) {
            while (newSize >= capacity) {
                capacity *= 2;
            }

            int* newData = new int[capacity];
            for (int i = 0; i < size; ++i) {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
        }

        // Зсуваємо елементи вправо, щоб звільнити місце під нові
        memmove(data + index + count, data + index,
                (size - index) * sizeof(int));

        for (int i = 0; i < count; ++i) {
            cin >> data[index + i];
        }

        size = newSize;
    }

    // Видалення count елементів починаючи з позиції index
    void erase(int index, int count) {
        // Зсуваємо елементи вліво, перезаписуючи видалені
        memmove(data + index, data + index + count,
                (size - index - count) * sizeof(int));
        size -= count;
    }
};

// Виведення масиву через пробіл
ostream& operator<<(ostream& out, const DynamicArray& array) {
    for (int i = 0; i < array.size; ++i) {
        if (i > 0) {
            out << ' ';
        }
        out << array.data[i];
    }
    return out;
}

int main() {
    DynamicArray array;
    int q;
    cin >> q;

    while (q--) {
        char command[9];  // "capacity" = 8 символів + '\0'
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index, count;
            cin >> index >> count;
            array.insert(index, count);
        } else if (strcmp(command, "erase") == 0) {
            int index, count;
            cin >> index >> count;
            array.erase(index, count);
        } else if (strcmp(command, "size") == 0) {
            cout << array.size << '\n';
        } else if (strcmp(command, "capacity") == 0) {
            cout << array.capacity << '\n';
        } else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << array[index] << '\n';
        } else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;
            array[index] = value;
        } else if (strcmp(command, "print") == 0) {
            cout << array << '\n';
        }
    }
}