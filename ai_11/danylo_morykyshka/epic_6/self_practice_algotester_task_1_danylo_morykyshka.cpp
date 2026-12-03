//Спільне у змінного
#include <iostream>
using namespace std;
struct Stack
{
    int arr[1000000];
    int top = 0;
    void push(int x)
    {
        arr[top] = x;
        top++;
    }
    void pop()
    {
        top--;
    }
    int back()
    {
        return arr[top -1];
    }
};
Stack st;
int myGcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;           
        b = r;           
    }
    return a;
}
int main()
{
    int n;
    cin >> n;
    while (n > 0)
    {
        char c;
        cin >> c;
        if(c == '+'){
            int x;
            cin >> x;
            if (st.top == 0)
            {
                st.push(x);
            }                  
            else{
                st.push(myGcd(st.back(), x));
            }
        }
        else if(c == '-'){
            st.pop();
        }
        else if(c == '?'){
            cout << st.back() << '\n';
        }

        n--;
    }
    
}