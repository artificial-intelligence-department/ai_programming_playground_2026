#include <iostream>
#include <cmath>
using namespace std;
constexpr double PI = 3.14159265358979323846;
int main(){
    cout << "Обчислення вартості покупки." << endl;
    cout << "Введіть початкові дані:" << endl;
    // [Критерій 2] в коді використана як мінімум одна дійсний з подвійною точністю змінна для зберігання цін
    double note_price;
    double pen_price;
    
    int note_number;
    int pen_number;

    cout << "Ціна зошита (грн.) > ";
    cin >> note_price;
    if(cin.fail() || note_price < 0){
        return 1;
    }
    cout << "Кількість зошитів (шт.) > ";
    cin >> note_number;
    if(cin.fail() || note_number < 0){
        return 1;
    }
    cout << "Ціна олівців (грн.) > ";
    cin >> pen_price;
    if(cin.fail() || pen_price < 0){
        return 1;
    }
    cout << "Кількість олівців (шт.) > ";
    cin >> pen_number;
    if(cin.fail() || pen_number < 0){
        return 1;
    }

    cout << "Вартість покупки: " << (note_price*note_number + pen_number*pen_price) << " грн." << endl;

    cout << endl << "Обчислення об'єму порожнистого циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;

    double cyl_rad;
    double hole_rad;
    double height;

    cout << "Радіус циліндра r1 > ";
    cin >> cyl_rad;
    if(cin.fail() || cyl_rad < 0){
        return 1;
    }
    cout << "Радіус отвору r2 > ";
    cin >> hole_rad;
    if(cin.fail() || hole_rad < 0 || hole_rad > cyl_rad){
        return 1;
    }
    cout << "Висота циліндра h > ";
    cin >> height;
    if(cin.fail() || height < 0){
        return 1;
    }

    cout << "Об'єм циліндра: " << PI*height*(pow(cyl_rad,2) - pow(hole_rad,2)) << endl;
}