#include <iostream>
using namespace std;

int main(){
    // Критерій 1: використано цілочисельні змінні для зберігання кількості пачок, печива та результату
    long long n, biscuits;
    long long res=0;
    cin>>n;
    
    // Критерій 15: використано оператори введення та виведення даних для зчитування вхідних значень і виводу відповіді
    for(int i=0; i<n; i++){
        cin>>biscuits;
        res +=biscuits-1;
    }
    cout<<res;
    return 0;
}
