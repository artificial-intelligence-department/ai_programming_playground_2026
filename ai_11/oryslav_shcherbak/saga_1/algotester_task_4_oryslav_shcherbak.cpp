#include <iostream>
using namespace std;

/*
Завдання 8, Макисмальне щастя
Група: ШІ-11
Автор: Щербак Орислав
*/

// Критерій 16: в коді використано свою структуру даних
struct Stack {
    // Критерій 17: в коді використано вказівники
    int* data;
    int size = 0;
    void push(int value) {
        data[size] = value;
        size++;
    }
    void pop() {
        size--;
    }
    int top() {
        return data[size - 1];
    }
};

int main() {
    int n;
    cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    Stack st;
    st.data = new int[n];
    int sum = 0;
    st.push(arr[0]);
    for (int i = 1; i < n; i++) {
        if (arr[i] == 7) {
            while (st.size > 1 && st.top() == 4) {
                st.pop();
                sum += 7 + st.top();
            }
            st.push(7);
        } else {
            if (i != n - 1 && st.top() == 7) {
                sum += 7 + arr[i + 1];
            } else {
                st.push(4);
            }
        }
    }
    int start = 0;
    if (st.data[0] == 4) {
        start = 1;
    }
    for (int i = start + 1; i < st.size - 1; i++) {
        sum += st.data[start] + st.data[i + 1];
    }
    if (start == 1 && st.size > 2) {
        sum += st.data[0] + st.top();
    }
    cout << sum << endl;
    delete[] arr;
    delete[] st.data;
    return 0;
}