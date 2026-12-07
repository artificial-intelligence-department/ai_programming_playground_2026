#include <iostream> 
#include <iomanip>
#include <cmath>
using namespace std;

int main () {
   cout << "Задача 1. Обчислення вартості покупки.\n";
   //Критерій 3 - double зберігає ціни з дробовою частиною
   double notebookPrice, pencilPrice;

   //Критерій 1 - int зберігає цілу кількість товарів
    int notebookCount, pencilCount;

    //Критерій 15 - cout виводить підказки, cin зчитує дані
    cout << "Введіть ціну зошита: ";
    cin >> notebookPrice;
    cout << "Введіть ціну олівця: ";
    cin >> pencilPrice;
    cout << "Введіть кількість зошитів: ";
    cin >> notebookCount;
    cout << "Введіть кількість олівців: ";
    cin >> pencilCount;

    double total = notebookPrice * notebookCount + pencilPrice * pencilCount;
    cout << fixed << setprecision(2);
    cout << "Загальна вартість покупки: " << total << " грн.\n";

    cout << "\nЗадача 2. Обчислення обʼєму порожнистого циліндра.\n";

    double r1, r2, h;

    const double PI = acos(-1.0);

    cout << "Зовнішній радіус циліндра (см): ";
    cin >> r1;
    cout << "Радіус отвору (см): ";
    cin >> r2;
    cout << "Висота циліндра (см): ";
    cin >> h;

    double volume = PI * h * (pow(r1, 2) - pow(r2, 2));
    cout << "Обʼєм порожнистого циліндра: " << volume << " см³.\n";

    return 0;
}