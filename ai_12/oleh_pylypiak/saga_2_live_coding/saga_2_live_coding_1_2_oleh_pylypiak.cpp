#include <iostream>
using namespace std;

int tabletky(int tabl[], int n, int M,int &day, int &fiksaciya, int &count){
    if(day>=n) return 0;
    if( ( tabl[day-2]+tabl[day-1] ) <=M){
        tabletky(tabl, n, M, day, fiksaciya, count)=tabl[day-2]+tabl[day-1];
    }
    else{
        if(count==0){
            fiksaciya=day+1;
            count++;
        }
        tabletky(tabl, n, M, day, fiksaciya, count)=M;
    }
    day++;
}

int main(){
    int a, b, M, n;
    int day=2;
    int sum=0;
    int fiksaciya;
    int count=0;
    
    if(!(cin >> a) || a<1 || a>M){
        cout << "Таблетки за 1-ий день має бути натуральне число,яке не преевищує М" << endl;
        return 0;
    }
    if(!(cin >> b) || b<1 || b>M){
        cout << "Таблетки за 2-ий день має бути натуральне число,яке не преевищує М" << endl;
        return 0;
    }
    if(!(cin >> M) || M>1000){
        cout << "Максимум таблеток 1000!" << endl;
        return 0;
    }
    if(!(cin >> n) || n<1 || n>30){
        cout << "Кількість курсу у місяці не може бути менша 1 або більшою за 30" << endl;
        return 0;
    }
    int tabl[n]={a, b};
    tabletky(tabl, n, M, day, fiksaciya, count);
    for(int i=0; i<n; i++){
        sum+=tabl[i];
    }
    cout << tabl[day] << endl;
    cout << sum << endl;
    if(count!=0){
        cout << fiksaciya << endl;
    }
    else {cout << count << endl;}
    return 0;
}