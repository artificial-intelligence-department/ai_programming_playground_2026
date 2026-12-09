// Andrii Stekhnovych AI-11 Task 3 variant 5
#include <iostream>
#include <cmath>
using namespace std;

// Використання власної структури даних
struct setPrice {
    float copybook;
    float cover;
};

int main() {
    setPrice s;
    cout << "=== Обчислення вартості покупки ===\nВведіть дані:\n";
    bool answer1 = false;
    float copybook_price;
    // Використання циклу while для валідації вводу
    while(!answer1) {
        cout << "Ціна зошита (грн.):  ";
        cin >> copybook_price;
        if(cin.fail() || copybook_price<=2.75) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка введення: ціна зошита - число, більше за 2.75"<< endl;

        } else {
            answer1=true;
            s.copybook=copybook_price;
        }
    }
    bool answer2 = false;
    float cover_price;
    while(!answer2) {
        cout << "Ціна обкладинок (грн.):  ";
        cin >> cover_price;
        if(cin.fail() || cover_price<=0.5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка введення: ціна зошита - число, більше за 0.5"<< endl;

        } else {
            answer2=true;
            s.cover=cover_price;
        }
    }
    bool answer3 = false;
    float quantity;
    while(!answer3) {
        cout << "Кількість комплектів:  ";
        cin >> quantity;
        if(cin.fail() || quantity<=7) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка введення: кількість комплектів - ціле число, більше за 7"<< endl;

        } else {
            answer3=true;
        }
    }
    cout << "Вартість покупки: " << (s.copybook+s.cover)*quantity << " грн." << endl;

    cout <<"\n=== Обчислення об'єму та площі поверхні кулі ===\n";

    const float PI = 3.141592;
    bool answer4 = false;
    float radius;
    while(!answer4) {
        cout << "Введіть радіус кулі: ";
        cin >> radius;
        if(cin.fail() || radius <=0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка введення: радіус - цисло, більше за 0."<< endl;

        } else {
            answer4=true;
        }
    }
    cout << "V = " << PI*pow(radius, 3)*3/4 << " од. куб." << endl;
    cout << "S = " << 4*PI*pow(radius, 2) << " од. кв." << endl;

    
}