#include <iostream>

using namespace std;

bool isLucky(int x){
    while(x > 0){
        int digit = x % 10;
        if(digit != 4 && digit != 7){
            return false;
        }
        x /= 10;
    }
    return true;
}
int Sum(int x){
    int sum = 0;
    //Пункт №8 - використано цикл do while для обчислення суми цифр числа
    do{
        sum += x % 10;
        x /= 10;
    }while(x > 0);
    return sum;
}

int main(){
int n;
cin >> n;
int count = 0;
for(int i = 1; i <= n; i++){
    int sum = Sum(i);
    if(isLucky(sum)){
        count++;
    }
}
cout << count << '\n';
return 0;
}