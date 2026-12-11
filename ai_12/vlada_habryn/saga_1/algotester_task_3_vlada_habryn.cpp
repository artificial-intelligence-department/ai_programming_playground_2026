#include <iostream>
using namespace std;
// Критерій 16: власна структура даних для збереження НСД елементів стека
struct Stack{
    int* a;
    int size;
};
// Критерій 12: рекурсивна функція для знаходження найбільшого спільного дільника
int nsd(int a, int b){
    if(b == 0){
        return a;
    }
    return nsd(b, a%b);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    char op;
    cin>>n;
    Stack s;
    s.a = new int[n+1];
    s.size = 0;
    s.a[0] = 0;
    for(int i = 0; i<n; i++){
        cin>>op;
        if(op == '+'){
            cin>>x;
            s.a[s.size+1] = nsd(s.a[s.size], x);
            s.size++;
        }
        else if(op == '-'){
            s.size--;
        }
        else if(op == '?'){
            cout<<s.a[s.size]<<'\n';
        }
    }
    delete[] s.a;
    return 0;
}
