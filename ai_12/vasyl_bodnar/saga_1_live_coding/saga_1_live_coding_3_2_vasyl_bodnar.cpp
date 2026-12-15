#include <iostream>
#include <cstdio>

using namespace std;

int main(){
    int n;
    printf("Введіть кількість типів печива: ");
    cin >> n;
    if(n < 0 || n > 100){
        printf("Помилка: дозволена кількість типів печива від 0 до 100.\n");
        return 0;
    }
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        printf("Помилка: неправильний тип вводу.\n");
        return 0;
    }
    int *a = new int[n];
    printf("Через пробіл введіть кількість печива кожного типу: ");
    for(int i=0;i<n;i++){
        cin >> a[i];
        if(a[i] < 1 || a[i] > 1000000000){
            printf("Помилка: кількість печива одного типу поза лімітом від 1 до 1000000000.\n");
            return 0;
        }
        if(cin.fail()){
            cin.clear();
            cin.ignore(10000, '\n');
            printf("Помилка: неправильний тип вводу.\n");
            return 0;
        }
    }
    int nsd(int a, int b){
        int smaller, biggest_dil;
        if(a < b) smaller = a;
        else smaller = b;
        for(int i=1;i<smaller;i++){
            if(a % i == 0 && b % i == 0){
                biggest_dil = i;
            }
        }
    }
}