#include <iostream>

using namespace std;

class Stack {
private:

    int top;
    int arr[100000];

public:
    Stack() { top = -1; }
    void push(int x) {   
        if (top >= 99999) {
            return;
        }
        arr[++top] = x;
    }

    int pop() { 
        if (top < 0) {
            return 0;
        }
        return arr[top--];
    }

    int peek() {
        if (top < 0) {
            return 0;
        }
        return arr[top];
    }
};

int main()
{   
    int n; cin >> n;
    int a[n];
    int count = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    Stack s;
    for (int i = 0; i < n; i++) {
        if (s.peek() == a[i]) continue;
        else count++;
        s.push(a[i]);
    }
    cout << count;
}

