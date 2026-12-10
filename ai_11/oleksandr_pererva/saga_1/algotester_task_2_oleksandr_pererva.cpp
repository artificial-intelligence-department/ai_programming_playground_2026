#include <iostream>

using namespace std;

// Критерій 16 - використано структуру даних для координат
struct Penguin{
    int x;
    int y;
};
// Критерій 12 - використано рекурсивну функцію для обчислення максимуму
// Критерій 13 - використано параметри та аргументи функції для обчислення
// Критерій 17 - використано вказівники для роботи з оригіналами змінних у функції
void max_p(Penguin* p, int k, int n, int* max_x, int* max_y){
    if(k==n){
        return;
    }
    if(p[k].x > *max_x){
        *max_x = p[k].x;
    }
    if(p[k].y > *max_y){
        *max_y = p[k].y;
    }
    max_p(p, k+1, n, max_x, max_y);
}
int main(){
    int n;
    if(!(cin>>n) || n < 1 || n>100000){
        cout<<"Помилка вводу"<<endl;
        return 1;
    }
    Penguin p[100000];
    for(int i = 0; i < n; i++){
        if(!(cin>>p[i].y) || p[i].y < 0 || p[i].y>1000000000){
            cout<<"Помилка вводу"<<endl;
            return 1;
        }
        if(!(cin>>p[i].x) || p[i].x < 0 || p[i].x>1000000000){
            cout<<"Помилка вводу"<<endl;
            return 1;
        }
    }
    int max_x=0,max_y=0;
    max_p(p, 0, n, &max_x, &max_y);
    long long t=0;
    int i=0;
    // Критерій 8 - використано цикл do while для обчислення часу
    do{
        t+=(max_x - p[i].x) + (max_y - p[i].y);
        i++;
    } while(i < n);
    cout<<t<<endl;
}