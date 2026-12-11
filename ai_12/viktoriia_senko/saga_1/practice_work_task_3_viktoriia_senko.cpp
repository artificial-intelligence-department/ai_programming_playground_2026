#include <iostream>
#include <iomanip>
using namespace std;

const double RATE = 0.03;

//Критерій 16: використано свою структуру даних для створення переліку значень потрібних для задачі 1
//Критерій 2: використано дійсні змінні float для запису значень опорів
struct ElectricalCircuit { float r1; float r2; float totalRes;};

//Критерій 17: використано вказівник для передавання значення опору за адресою
void TotalResult(ElectricalCircuit *resistance){
    if(resistance !=nullptr){
        resistance->totalRes = resistance->r1 + resistance->r2;
    }
}
double CalcDeposit(double curSum, int years, double rate){
    if(years<=0) return curSum;
    //Критерій 12: використано рекурсивну функцію для обчислення фінальної суми на основі попередніх значень
    return CalcDeposit(curSum*(1.0 + rate), years-1, rate);
}

int main(){
    cout <<"-----Обчислення опору електричного ланцюга-----"<<endl;
    ElectricalCircuit circuit;
    cout <<"Введіть початкові дані:"<<endl;
    cout <<"Величина першого опору (Ом) > ";
    cin >> circuit.r1;
    cout << "Величина другого опору (Ом) > ";
    cin >>circuit.r2;
    //Критерій 9: використано цикл while для повторного вводу при неправильному значенні
    while (cin.fail() || circuit.r1 < 0 || circuit.r2 < 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: опір не може бути від'ємним, спробуйте ще раз." << endl;
        cout << "Величина першого опору (Ом) > ";
        cin >> circuit.r1;
        cout << "Величина другого опору (Ом) > ";
        cin >> circuit.r2;
    }
    TotalResult(&circuit);
    cout << fixed <<setprecision(2);
    cout <<"Опір ланцюга: "<<circuit.totalRes<<" Ом"<<endl;
    cout <<endl<<endl;

    cout<<"-----Визначення суми внеску в банку «Альфа-Омега»-----"<<endl;
    double firstDeposit;
    int recalculations = 2;

    //Критерій 8: використано цикл do while для гарантованого 1 проходу та повторного вводу при помилці
    do{
        cout<<"Введіть Ваш первинний внесок: ";
        cin >> firstDeposit;
        if(firstDeposit <=0) cout<<"Помилка: внесок мусить бути більшим за 0. Спробуйте ще раз."<<endl;
    }while(firstDeposit <=0);
    double finalDeposit = CalcDeposit(firstDeposit, recalculations, RATE );
    cout << fixed <<setprecision(2);
    cout<<"Сума Вашого внеску після 2-х перерахунків: "<< finalDeposit<<endl;
    return 0;
}