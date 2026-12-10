/*
Lab 4 task 1
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

int main(){
    const int max_n = 100;
    int a[max_n];
    int n;
    cout<<"Введіть кількість елементів (від 5 до 100): ";
    if(!(cin >> n) || n > max_n || n < 5){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    srand(static_cast<unsigned int>(time(nullptr)));
    int min = 1, max = 100;
    for(int i = 0; i < n; i++){
        a[i] = min + rand() % (max - min + 1);
    }
    cout << "Масив елементів: ";
    for(int i = 0; i < n; i++){
        cout<<a[i]<< " ";
    }
    cout<<endl;
    for(int i = 0; i < n - 5; i++){
        a[i] = a[i+5];
    }
    n-=5;
    for(int i = 0; i < 3; i++){
        a[n + i] = min + rand() % (max - min + 1);
    }
    n+=3;
    cout << "Новий масив елементів: ";
    for(int i = 0; i < n; i++){
        cout<<a[i]<< " ";
    }
}