#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    int h, y , m;
    if (!(cin >> hex>> h)){
        cout << "Значення не введено"<< endl;
    }
    if (!(cin>>dec >>y >>m) || 2000>y || 2300<y || m<1 || m >12){
        cout << "Введено значення, що виходять за межі"<< endl;
    }

    int year = 2000+ h / 65536;
    int month = (h/256)%256;
    int term = h %256;

    cout << setw(2)<<setfill('0')<< month<<"."<<year<<endl;

    int total=year*12+ month-1 + term;
    int endyear=total/12;
    int endmonth = total%12+1;
    cout <<setw(2)<<setfill('0')<< endmonth<<"."<<endyear<<endl;

    int now= y*12 +m-1;
    if (total <now) {
        cout << "EXPIRED"<<endl;
    }
    else cout<< "OK"<<endl;

    switch (month){
        case 1:
        case 2:
        case 12:{
            cout << "WINTER"<<endl;
            break;
        }
        case 3:
        case 4:
        case 5:{
            cout << "SPRING"<<endl;
            break;
        }
        case 6:
        case 7:
        case 8:{
            cout << "SUMMER"<<endl;
            break;
        }
        case 9:
        case 10:
        case 11:{
            cout << "AUTUMN"<<endl;
            break;
        }
        default:
            cout<<"Такого місяця не існує";
            break;
    }


    return 0;
}