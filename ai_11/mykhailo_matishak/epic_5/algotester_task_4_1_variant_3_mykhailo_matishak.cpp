/*Лабораторна 4, варіант 3. Задача: розподіл масиву за остачею від ділення на 3 (з використанням STL)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
#include <algorithm>

using namespace std;

bool cmp(int x, int y){
    if(x % 3 != y % 3){
        return x % 3 < y % 3;
    }
    if(x % 3 == 1){
        return x > y;
    }
    return x < y;
}

int main(){
    int a[1000];
    int n;

    cin >> n;
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a, a + n, cmp);
    int d = unique(a, a + n) - a;
    cout << d << endl;
    for(int i = 0; i < d; i++){
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}