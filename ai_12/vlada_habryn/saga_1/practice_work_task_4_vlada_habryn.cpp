#include <iostream>
using namespace std;

int main(){
    // Критерій 7: двовимірний масив для збереження таблиці степенів двійки
    int table[11][2];
    int i = 0;
    int power = 1;
    // Критерій 8: цикл do while для заповнення таблиці
    do{
        table[i][0] = i;
        table[i][1] = power;
        power *=2;
        i +=1;
    // Критерій 9: цикл while для виведення таблиці
    }while(i<11);
    i = 0;
    while (i<11){
        cout<<"2^"<<table[i][0]<<" = "<<table[i][1]<<endl;
        i++;
    }

    return 0;
}