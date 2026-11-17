//селф практіс task 2, примітивна довга арифметика
#include <iostream>
using namespace std;
struct Stack{
    char* arr;
    int topIndex;
    Stack(int cap){
        arr = new char[cap];
        topIndex = -1;
    }
    ~Stack(){
        delete[] arr;
    }
    void push(char a){//префіксно щоб не виходило за межі
        arr[++topIndex] = a;
    }
    void pop(){
        if(topIndex >= 0) topIndex--;
    }
    char top() const{
        return arr[topIndex];
    }
    bool empty() const{
        return topIndex == -1;
    }
};
int main(){
    long long x, n, k;
    cin >> x >> n >> k;
    Stack lifo(n + k + 25);
    long long extra = 0;
    for(long long p = 0; p <= n + k - 2; p++){//максимальний індекс(к-сть знаків)
        long long L = (p - n + 1 > 0) ? (p - n + 1) : 0;
        long long R = (k - 1 < p) ? (k - 1) : p;//межі для кількості символів
        long long count = R - L + 1;
        long long sum = count * x + extra;
        lifo.push(char('0' + (sum % 10)));
        extra = sum / 10;//юзаєм стек щоб виводити зліва направо 
    }
    while(extra > 0){
        lifo.push(char('0' + (extra % 10)));
        extra /= 10;//залишок можливо треба ще довкласти
    }
    while(!lifo.empty()){
        cout << lifo.top();
        lifo.pop();
    }
    return 0;
}