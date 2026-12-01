/*
Белаш Матвій ШІ-12
Завдання з алготестеру "Борщ, картопля і салат"
*/
#include <iostream>
#include <cmath>
using namespace std;

struct Dish { int a; int b; int c; };

void sort(int* arr, int left, int right){

    if (left >= right) return;
    
    int i = left;
    int j = right;
    int pivot = arr[left + (right - left) / 2]; // Опорний елемент з середини

    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) sort(arr, left, j);
    if (i < right) sort(arr, i, right);
}

int main(){

    int n = 0;
    cin >> n;

    Dish frien[n];
    int aa[n], ab[n], ac[n];
    for(int i = 0; i < n; i ++){
        cin >> frien[i].a >> frien[i].b >> frien[i].c;
        aa[i] = frien[i].a;
        ab[i] = frien[i].b;
        ac[i] = frien[i].c;
    }

    sort(aa, 0, n - 1);
    sort(ab, 0, n - 1);
    sort(ac, 0, n - 1);

    Dish median;
    median.a = aa[n / 2];
    median.b = ab[n / 2];
    median.c = ac[n / 2];

    int sum = 0;
    for(int i = 0; i < n; i ++){
        sum += std::abs(median.a - frien[i].a) + std::abs(median.b - frien[i].b)  + std::abs(median.c - frien[i].c);
    }
    cout << sum;

    return 0;
}