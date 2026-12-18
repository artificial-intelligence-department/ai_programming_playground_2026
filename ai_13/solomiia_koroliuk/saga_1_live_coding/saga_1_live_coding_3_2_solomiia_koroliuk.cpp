/*
    Подальший хід розв'язання задачі. 

    1. Знайти НСД чисел a та b з алгоритмом рекурсивно;
    2. Викликати функцію для заданого масиву;
    3. Поділити циклом for значення масиву на НСД;
    4. Вивести ці значення циклом;
    5. У циклі for пройтися по отриманих значеннях та просумувати їх у змінну count;
    6. Вивести значення count;
    7. Окремо провалідувати ввід значень (межі, сторонні символи).
*/

#include <iostream>

using namespace std;

int findMax(int a[], int n);
int recursion(int a, int b);


int main(){

    int n;
    cin >> n;

    in (n < 1 || n > 100) return 0;


    int a[1000000000];

    for (int i = 0; i < n; i++){
        cin >> a[i];
    }

    // cout << findMax(a);

    return 0;
}

int findMax(int a[], int n){
    int mx = 0;
    for (int i = 0; i < n; i++){
        if (a[i] > mx) mx = a[i];
    }

    return mx;
}

// int recursion(int a, int b){
//     if ()
//     return mx / 2 +
// }