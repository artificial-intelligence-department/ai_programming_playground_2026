#include<iostream>
using namespace std;

int main(){
    int n;
    int a[1000];

    if(!(cin >> n) || n < 1 || n > 100){
        cout << "Помилка. Кількість видів печива має бути в межах від 1 до 100 " << endl;
        return 1;
    }
    
    int sum = 0;
    for(int i = 0; i < n; i++){
       if(!(cin >> a[i]) || a[i] < 1){
        cout << "Помилка. Значення в неправильному діапазоні" << endl;
       }   
    }
     for(int i = 0; i < n; i++){
        sum += a[i];
     }

    while(sum > 0){
        

        
    }
    return 0;
}