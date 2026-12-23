#include <iostream>
using namespace std;

int main(){
    char code[] = "0123456789ABCDEF";
    int y, m;
    cin >> code >> hex >> y >> m;
    if(y < 2000 || y > 2300 || m < 1 || m > 12){
        cout << "Помилка. Ви ввели некоректні дані";
        return 1;
    }
    //виділити частини коду через / та %
    //int year = 2000 + first 2 digits;
    //int month = second 2 digits;
    //int expirationInMonths = last 2 digits;
    //cout << month << "." << year << endl;
    //int monthExpiring;
    //int yearExpiring;
    //cout << monthExpiring << "." << yearExpiring;
    int month;
    int season;
    if(month == 12 || month == 1 || month == 2){
        season = 1;
    }
    if(month >= 3 && month <= 5){
        season = 2;
    }
     if(month >= 6 && month <= 8){
        season = 3;
    }
     if(month >= 9 && month <= 11){
        season = 4;
    }
    
    switch(season){
    case 1 :
    cout << "WINTER" << endl;
    case 2 :
    cout << "SPRING" << endl;
    case 3 :
    cout << "SUMMER" << endl;
    case 4 :
    cout << "AUTUMN" << endl;
    }
    return 0;
}