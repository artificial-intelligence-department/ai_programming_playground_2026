/*
Task: lab 5v1
Name: Vasyl Yakubovskyi
Group: ШІ-14(II)
*/


#include<iostream>

using namespace std;

int main(){
    unsigned long long a = 0;
    cin >> a;

    int N = 0;
    cin >> N;

    int R = 0, C = 0;
    for(int i = 0; i < N; i++){
        cin >> R >> C;
        unsigned long long k = 0;
        //проходимось по рядку міняємо стан ламапочок
        int Cj = 8;
        while(Cj>0){
            k = 8*(R-1) + (Cj-1);
            a ^= (1ULL << k);
            Cj--;
        }
        //проходомись по стовпці міняємо стан ламапочок
        int  Rj = 8;
        while(Rj > 0){
            k = 8*(Rj-1) + (C-1);
            a ^= (1ULL << k);
            Rj--;
        }
        //міняємо стан лампочки ту з якої починали
        k = 8*(R-1) + (C-1);
        a ^= (1ULL << k);
        
    } 

    unsigned long long b = a;
    cout << b << endl;

    return 0;
} 