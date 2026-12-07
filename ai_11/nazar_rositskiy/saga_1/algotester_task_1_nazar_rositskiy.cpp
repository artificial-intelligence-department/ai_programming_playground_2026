//Цікава гра
#include <iostream>

using namespace std;

int main(){
    //в коді використана як мінімум одна цілочисельна змінна(для зберігання даних)
    int a,b;
    cin >> a >> b;
    if((a*b) % 2){
        cout << "Imp";
    } else {
        cout << "Dragon";
    }
}