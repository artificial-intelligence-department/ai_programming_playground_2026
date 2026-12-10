#include <iostream>
using namespace std;

// параметри функції копії змінних значення які передали
double V(double W, double H, double L) 
{
    double result;
    result = H*W*L;
    return result;
}

bool valid(double value){
    if (cin.fail() || value < 0 || cin.peek() != '\n'){ 
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Хибне значення!" << endl;
        return false;
    } else {
        return true;
    }
}

int main()
{
    while (true){ //  використав while цикл для повторного обчислення V
        cout << "Обчислення об'єму паралелепіпеда." << endl;
        cout << "Уведіть початкові дані: " << endl;
        double W;
        double H;
        double L;
        cout << "ширина (см) > ";
        cin >> W;
        if (!valid(W)){
            continue; //  використаний continue для здійснення одразу наступного циклу
        }
        cout << "висота (см) > ";
        cin >> H;
        if (!valid(H)){
            continue;
        }
        cout << "довжина (см) > ";
        cin >> L;
        if (!valid(L)){
            continue;
        }
        cout << "Об'єм паралелепіпеда " << V(W, H, L) << " см куб" << endl; // тут передав аргументи для функції V
        cout << "Для завершення натисніть клавішу <Enter> або будь-який інший для продовження" << endl;
        cin.ignore(1000, '\n');
        if (cin.get() == '\n'){
            break; // використаний break для виходу з циклу while
        }
    }
    cout << "Переведення фунтів в кілограми" << endl;
    const double pound = 405.9;
    const int gram_to_kg = 1000; // цілочисельна константа для вереведення грам у кілограми
    bool leave = false;
    do { // використав цикл do while де спершу виконуються дії потім перевіряється умова для продовження
        double weight = 0;
        cout << "Вага в фунтах > ";
        cin >> weight;
        if (valid(weight)){
            weight = weight*pound/gram_to_kg;
        } else {
            continue;
        }
        cout << "Вага становить " << weight << " кг" << endl;
        cout << "Для завершення натисніть клавішу <Enter> або будь-який інший для продовження" << endl;
        cin.ignore(1000, '\n');
        if (cin.get() == '\n'){
            leave = true;
        }
    } while (!leave);
    return 0;
} 