/*
Назва: алготестер 78 клас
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

// Шаблон класу для роботи з узагальненим типом T
template <typename T>
class DynamicArray {
private:
    T* data;
    int sz;
    int cap;

public:
    // Виділяємо початкову пам'ять на 1 елемент
    DynamicArray() : data(new T[1]), sz(0), cap(1) {}

    // Звільняємо пам'ять при знищенні об'єкта
    ~DynamicArray() {
        delete[] data;
    }

    int size() const { return sz; }
    int capacity() const { return cap; }

    // Перевантаження [] для читання та зміни елемента 
    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    void insert(int index, int count, const T* values) {
        if (count <= 0) return;
        int new_sz = sz + count;

        // Якщо пам'яті не вистачає — подвоюємо місткість
        if (new_sz >= cap) {
            while (cap <= new_sz) cap *= 2;
            T* new_data = new T[cap];

            for (int i = 0; i < index; i++) new_data[i] = data[i];
            for (int i = 0; i < count; i++) new_data[index + i] = values[i];
            for (int i = index; i < sz; i++) new_data[i + count] = data[i];

            delete[] data; // Очищуємо старий масив
            data = new_data;
        } else {
            // Зсуваємо елементи вправо з кінця, щоб не затерти дані
            for (int i = sz - 1; i >= index; i--) data[i + count] = data[i];
            for (int i = 0; i < count; i++) data[index + i] = values[i];
        }

        sz = new_sz;
    }

    // Перекриваємо видалені елементи зсувом вліво
    void erase(int index, int count) {
        for (int i = index + count; i < sz; i++) {
            data[i - count] = data[i];
        }
        sz -= count;
    }
};

// Перевантаження << для виводу масиву
template <typename T>
ostream& operator<<(ostream& out, const DynamicArray<T>& arr) {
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

    // Створюємо шаблонний масив із параметром int
    DynamicArray<int> arr;
    char cmd[20];

    for (int step = 0; step < q; step++) {
        cin >> cmd;

        if (isEqual(cmd, "insert")) {
            int index, count;
            cin >> index >> count;
            int* temp = (count > 0) ? new int[count] : 0;
            for (int i = 0; i < count; i++) cin >> temp[i];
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