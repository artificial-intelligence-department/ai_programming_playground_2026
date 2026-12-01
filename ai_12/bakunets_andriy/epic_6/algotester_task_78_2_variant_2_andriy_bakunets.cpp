#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamMasiv {
private:
    void growth(int newsize) {
        if (newsize < capacity) {
            return;
        }
        int newcap = capacity;
        if (newcap == 0) {
            newcap = 1;
        }
        while (newcap <= newsize) {
            newcap *= 2;
        }
        T* newmasiv = new T[newcap];
        for (int i = 0; i < size; i++) {
            newmasiv[i] = masiv[i];
        }

        delete[] masiv;
        masiv = newmasiv;
        capacity = newcap;
    }

public:
    T* masiv;
    int size;
    int capacity;

    DynamMasiv() {
        masiv = new T[1];
        size = 0;
        capacity = 1;
    }

    ~DynamMasiv() {
        delete[] masiv;
        masiv = nullptr;
    }

    void insert(int index, T* arr, int n) {
        growth(size + n);
        for (int i = size - 1; i >= index; i--) { // зсув елементів масиву вправо на n позицій, щоб потім замінити
            masiv[i + n] = masiv[i];
        }

        for (int i = 0; i < n; i++) {
            masiv[index + i] = arr[i];
        }

        size += n;
    }

    void erase(int index, int n) {
        for (int i = index + n; i < size; i++) { // зсув елементів масиву вліво на n позицій, щоб потім видалити
            masiv[i - n] = masiv[i];
        }
        size -= n;
    }

    T& operator[](int i) {
        return masiv[i];
    }
};

template <typename T>
ostream& operator<<(ostream& os, const DynamMasiv<T>& a) {
    for (int i = 0; i < a.size; i++) {
        if (i > 0) {
            os << " ";
        }
        os << a.masiv[i];
    }
    return os;
}

int main() {
    DynamMasiv<int> a;

    int q;

    cin >> q;

    char command[16];

    for (int i = 0; i < q; i++) {
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int* arr = new int[n];

            for (int j = 0; j < n; j++) {
                cin >> arr[j];
            }

            a.insert(index, arr, n);
            delete[] arr;

        }

        else if (strcmp(command, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            a.erase(index, n);
        }

        else if (strcmp(command, "size") == 0) {
            cout << a.size << endl;
        }

        else if (strcmp(command, "capacity") == 0) {
            cout << a.capacity << endl;
        }

        else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << a[index] << endl;
        }

        else if (strcmp(command, "set") == 0) {
            int index, m;
            cin >> index >> m;
            a[index] = m;
        }

        else if (strcmp(command, "print") == 0) {
            cout << a << endl;
        }
    }

    return 0;
}