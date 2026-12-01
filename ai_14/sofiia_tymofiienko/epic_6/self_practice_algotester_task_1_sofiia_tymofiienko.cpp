#include <iostream>
#include <string>
#include <sstream>
using namespace std;
struct DynamicArray {
    long long* data;
    int sz;
    int cap;
    DynamicArray() {
        sz = 0;
        cap = 1;
        data = new long long[cap];
    }
    ~DynamicArray() {
        delete[] data;
    }
    int lowerBound(long long val) const {
        int l = 0, r = sz;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (data[mid] < val) l = mid + 1;
            else r = mid;
        }
        return l;
    }
    int upperBound(long long val) const {
        int l = 0, r = sz;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (data[mid] <= val) l = mid + 1;
            else r = mid;
        }
        return l;
    }
    void insertSorted(long long val) {
        int pos = lowerBound(val);
        if (sz == cap) {
            int newCap = cap * 2;
            long long* newData = new long long[newCap];
            for (int i = 0; i < pos; i++) {
                newData[i] = data[i];
            }
            newData[pos] = val;
            for (int i = pos; i < sz; i++) {
                newData[i + 1] = data[i];
            }
            delete[] data;
            data = newData;
            cap = newCap;
        } else {
            for (int i = sz; i > pos; i--) {
                data[i] = data[i - 1];
            }
            data[pos] = val;
        }
        sz++;
    }
    int countRange(long long a, long long b) const {
        if (a >= b) return 0;
        int leftIdx = upperBound(a);
        int rightIdx = lowerBound(b);
        return (rightIdx > leftIdx) ? (rightIdx - leftIdx) : 0;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    string line;
    getline(cin, line);

    DynamicArray arr;

    for (int i = 0; i < n; i++) {
        getline(cin, line);
        stringstream ss(line);
        long long a, b;
        ss >> a;
        if (ss >> b) {
            cout << arr.countRange(a, b) << "\n";
        } else {
            arr.insertSorted(a);
        }
    }

    return 0;
}
