#include <iostream>
#include <cmath>
using namespace std;
int main() {
    float priceNotebook, pricePencil; // 2. в коді використана як мінімум одна дійсна змінна: для збереження цін зошита і олівців
    int countNotebook, countPencil; //1. в коді використана як мінімум одна цілочисельна змінна: для збереження кількості зошитів і олівців
    cout << "===Обчислення вартості покупки===" << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Ціна зошита (грн.) ";
    cin >> priceNotebook; // 15. в коді використано оператори виведення та введення даних:  cout виводить запити, cin зчитує значення, які вводить користувач
    cout << "Кількість зошита (грн.) ";
    cin >> countNotebook;
    cout << "Ціна олівців (грн.) ";
    cin >> pricePencil;
    cout << "Кількість олівців ";
    cin >> countPencil;
    if (priceNotebook < 0 || pricePencil < 0 || countNotebook < 0 || countPencil < 0)
    {
        cout << "Помилка: ціни й кількість не можуть бути від'ємними" << endl;
        return 0;
    }
    double value = priceNotebook * countNotebook + pricePencil * countPencil;
    cout << "Вартість покупки: " << value << " грн."<< endl;
    cout << "===Обчислення об'єму порожнистого циліндра===" << endl;
    double h, r1, r2;
    cout << "Введіть радіус циліндра: ";
    cin >> r1;
    cout << "Введіть радіус отвору: ";
    cin >> r2;
    cout << "Введіть висоту циліндра: ";
    cin >> h;
    if (r1 <=0 || r2 <= 0 || h <= 0 || r2 >= r1)
    {
        cout << "Помилка: радіуси й висота мають бути додатними, а r2 меншим за r1" << endl;
        return 0;
    }
    double V = 3.14 * h * (pow(r1, 2) - pow(r2, 2));
    cout << "Об'єм порожнистого циліндра: " << V << endl;
    return 0;
}