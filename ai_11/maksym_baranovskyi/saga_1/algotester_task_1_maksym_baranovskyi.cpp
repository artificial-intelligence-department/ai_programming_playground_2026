#include <iostream>
using namespace std;

const int MAX_NUM = 1000000;

// вимога 6: одновимірний масив, зберігаємо всі числа, що були введені;
int a[MAX_NUM];

int main(){

    int n;
    cin >> n;
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    int count = 0;
    int min = a[0];

    // вимога 17: вказівник p проходить масив від першого до останнього елемента;
    for(int* p = a; p < a + n; p++){
        if(*p <= min){
            min = *p;
            count++;
        }
    }

    cout << count << endl;
    return 0;
}
