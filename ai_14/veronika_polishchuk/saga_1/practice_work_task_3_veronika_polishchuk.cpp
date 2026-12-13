#include <iostream>
#include <iomanip>


using namespace std;


int main(){
   double deposit, rate, income, total;


   // Вимога 1: цілочисельна змінна int.
   // Використана, бо термін внеску задається цілою кількістю днів.
   int days;


   // Вимога 4: цілочисельна константа.
   // Кількість днів у році, значення не змінюється під час роботи програми.
   const int YEAR = 365;


   // Вимога 15: оператори введення cin і виведення cout.
   // Використані для введення початкових даних та виведення результатів.
   cout << "Обчислення величини доходу по внеску." << endl;
   cout << "Введіть початкові дані:" << endl;
   cout << "Величина внеску (грн.) > ";
   cin >> deposit;
   cout << "Термін внеску (днів) > ";
   cin >> days;
   cout << "Процентна ставка (річних в %) > ";
   cin >> rate;


   income = deposit * rate / 100 * days / YEAR;
   total = deposit + income;


   cout << fixed << setprecision(2);
   cout << "Дохід: " << income << " грн." << endl;
   cout << "Сума, після закінчення терміну внеску: " << total << " грн." << endl;


   const double PI = 3.14159265358979;
   double r1, r2, h, V;


   cout << endl;
   cout << "Обчислення об'єму порожнистого циліндра." << endl;
   cout << "Радіус циліндра r1 > ";
   cin >> r1;
   cout << "Радіус отвору r2 > ";
   cin >> r2;
   cout << "Висота циліндра h > ";
   cin >> h;


   V = PI * h * (r1 * r1 - r2 * r2);


   cout << "Об'єм циліндра V = " << V << endl;


   return 0;
}
