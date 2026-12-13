#include <iostream>
using namespace std;

// Критерій 17: вказівники, передача масиву у функцію
void findMin(int &indexMin, float *m, int n){
    if(n==0) return;
    indexMin = 0;
    float Min = m[0];
    for(int i = 1; i < n; i++){
        if(Min > m[i]){
            Min = m[i];
            indexMin = i;
        }
    }
}

void findMax(int &indexMax, float *m, int n){
    if(n==0) return;
    indexMax = 0;
    float Max = m[0];
    for(int i = 1; i < n; i++){
        if(Max < m[i]){
            Max = m[i];
            indexMax = i;
        }
    }
}

float findAvg(float *m, int n){
    if(n==0) return 0;
    float sum = 0;
    for(int i = 0; i < n; i++){
        sum += m[i];
    }
    return sum / n;
}

int main(){
    // Критерій 1: цілочисельна змінна, розмір послідовності
    int n;
    cout<<"Введіть кількість чисел послідовності(більше 0):  ";
    if(!(cin>>n) || n<=0){
        cout<<"Некоректний ввід\n";
        return 0;
    }
    // Критерій 6: одновимірний масив, числа послідовності
    float *m = new float[n];
    for(int i=0; i < n; i++){
        cout<<"Введіть "<<i+1<<" елемент: ";
        if(!(cin>>m[i])){
            cout<<"Некоректний ввід\n";
            delete[] m;
            return 0;
        }
    }
    int indexMin,indexMax;
    findMin(indexMin, m, n);
    findMax(indexMax, m, n);
    float avg = findAvg(m, n);
    cout<<"\nСереднє арифметичне послідовності: "<<avg;
    cout<<"\nМінімальне число послідовності: "<<m[indexMin]<<" (елемент "<<indexMin+1<<")";
    cout<<"\nМаксимальне число послідовності: "<<m[indexMax]<<" (елемент "<<indexMax+1<<")\n";
    delete[] m;

    return 0;
}