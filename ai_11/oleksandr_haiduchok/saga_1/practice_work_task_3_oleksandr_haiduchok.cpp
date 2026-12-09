#include <iostream>
using namespace std;
int main(){
    cout << " -Переторення числа в грошовий формат-\n";
    float suma = 0; // в коді використана як мінімум одна дійсна змінна для зчитування суми
    int hrn = 0; 
    int cop = 0;
    bool check1 = false;
    while(!check1){
    cout << "Введіть суму: ";
    cin >> suma;
    if(cin.fail() || suma < 0){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ви ввели не правильне значення\n";
    }
    else{
        check1 = true;
    }
}
    hrn = suma;
    cop = (suma - hrn) * 100 + 0.5;
    if(cop == 100){
        hrn++;
        cop = 0;
    }
    cout << suma << " грн. - це ";
    cout << hrn << " грн. ";
    if(cop < 10){
        cout << "0";
    }
    cout << cop << " коп.\n";
    cout << " -Виконання розрахунків-\n";
    int days = 30 - 4;
    int hours = 8 - 1;
    int shayb = 0;
    int all8hour = 0;
    int allday = 0;
    int allmonth = 0;
    bool check2 = false;
    while(!check2){
    cout << "Введіть KOL шайб: ";
    cin >> shayb;
    if(cin.fail() || shayb < 0){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ви ввели не правильне значення\n";
    }
    else{
        check2 = true;
    }
}
    all8hour = hours * shayb;
    cout << "Вісім годин: " << all8hour << "\n";
    for(int i = 1; i <= 2; i++){
        allday += all8hour;
    }
    cout << "Весь день: " << allday << "\n";
    allmonth = allday * days;
    cout << "Весь місяць: " << allmonth << "\n";
    return 0;
}