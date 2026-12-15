#include <iostream>
using namespace std;

int main(){
    int n, b;
    cin >> n;
    cin >> b;

    char digit [50];

    if (b < 2 || b > 16){
        cout << "Помилка: b має лежати в межах 2 ≤ b ≤ 16";
        return 1;
    }
    
    int count = 0;
    while (n != 0){
        int dig = n % 2;
        n = n / 2;
        count ++;
        int number = number * 10 + dig;      
    }
    






}