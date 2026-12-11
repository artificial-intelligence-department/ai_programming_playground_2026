/*
    Algotester Lab 78_2, Variant 2, Момоток Артем, ШІ-13
*/
#include <iostream>

using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data_;
    int size_;
    int capacity_;

    // ємність завжди залишається строго більшою за потрібну кількість
    void grow(int needed) {
        if (needed < capacity_) return;
        int newCapacity = capacity_;
        while (newCapacity <= needed) newCapacity *= 2;
        T* fresh = new T[newCapacity];
        for (int i = 0; i < size_; i++) fresh[i] = data_[i];
        delete[] data_;
        data_ = fresh;
        capacity_ = newCapacity;
    }

public:
    DynamicArray() : data_(new T[1]), size_(0), capacity_(1) {}
    ~DynamicArray() { delete[] data_; }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    int size() const { return size_; }
    int capacity() const { return capacity_; }

    // вставляє n елементів з масиву src на позицію index
    void insert(int index, const T* src, int n) {
        if (index < 0) index = 0;
        if (index > size_) index = size_;
        if (n <= 0) return;
        grow(size_ + n);
        for (int i = size_ - 1; i >= index; i--) data_[i + n] = data_[i];
        for (int i = 0; i < n; i++) data_[index + i] = src[i];
        size_ += n;
    }

    // видаляє до n елементів, починаючи з index
    void erase(int index, int n) {
        if (index < 0 || index >= size_ || n <= 0) return;
        if (n > size_ - index) n = size_ - index;
        for (int i = index + n; i < size_; i++) data_[i - n] = data_[i];
        size_ -= n;
    }

    T& operator[](int i) { return data_[i]; }
    const T& operator[](int i) const { return data_[i]; }

    friend ostream& operator<<(ostream& os, const DynamicArray& a) {
        for (int i = 0; i < a.size_; i++) {
            if (i != 0) os << ' ';
            os << a.data_[i];
        }
        return os;
    }
};

bool same(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DynamicArray<long long> arr;
    int q;
    cin >> q;

    char cmd[16];
    while (q--) {
        cin >> cmd;
        if (same(cmd, "insert")) {
            int index, n;
            cin >> index >> n;
            long long* tmp = new long long[n > 0 ? n : 1];
            for (int i = 0; i < n; i++) cin >> tmp[i];
            arr.insert(index, tmp, n);
            delete[] tmp;
        } else if (same(cmd, "erase")) {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        } else if (same(cmd, "size")) {
            cout << arr.size() << '\n';
        } else if (same(cmd, "capacity")) {
            cout << arr.capacity() << '\n';
        } else if (same(cmd, "get")) {
            int index;
            cin >> index;
            cout << arr[index] << '\n';
        } else if (same(cmd, "set")) {
            int index;
            long long value;
            cin >> index >> value;
            arr[index] = value;
        } else if (same(cmd, "print")) {
            cout << arr << '\n';
        }
    }
    return 0;
}