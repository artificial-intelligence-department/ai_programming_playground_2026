#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
};

struct Stack {
    Node* top = nullptr;
    int size = 0;

    void push(int val) {
        top = new Node{val, top};
        size++;
    }

    void pop() {
        Node* removed = top;
        top = top->next;
        delete removed;
        size--;
    }

    ~Stack() {
        while (top != nullptr) {
            pop();
        }
    }
};

int candies[200000];

int main() {
    int n;
    cin >> n;

    int sevensCount = 0;
    for (int i = 0; i < n; i++) {
        cin >> candies[i];
        if (candies[i] == 7) sevensCount++;
    }

    if (sevensCount == 0) {
        cout << 8 * (n - 2) << endl;;
        return 0;
    }

    Stack st;
    st.push(candies[0]);
    long long totalHappiness = 0;

    for (int i = 1; i < n; i++) {
        if (candies[i] == 7) {
            while (st.top->value == 4 && st.top->next != nullptr) {
                totalHappiness += st.top->next->value + 7;
                st.pop();
            }
            st.push(7);
        } else if (i < n - 1 && st.top->value == 7) {
            totalHappiness += 7 + candies[i + 1];
        } else {
            st.push(4);
        }
    }

    int middleSevens = st.size - 2;
    int first = candies[0];
    int last = candies[n - 1];

    if (middleSevens >= 1) {
        totalHappiness += first + last;
    }
    if (middleSevens >= 2) {
        int biggerEdge = (first > last) ? first : last;
        totalHappiness += biggerEdge + 7;
        totalHappiness += 14 * (middleSevens - 2);
    }

    cout << totalHappiness << endl;
    return 0;
}