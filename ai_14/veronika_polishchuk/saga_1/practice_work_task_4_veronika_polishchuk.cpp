#include <iostream>
#include <cmath>
#include <iomanip>


using namespace std;


// Вимога 13: параметр функції x (при виклику в main аргументом є число -4).
// Вона виводить один рядок таблиці і викликає себе для x + 0.5.
void table(double x) {
   // Вимога 5: умовний оператор if
   // Перевіряє, чи аргумент x перевищив допустиму межу.
   if (x > 4) {
       return;
   }
   double y = fabs(x - 2) + fabs(x + 1);


   cout << setw(5) << x << setw(7) << y << endl;


   table(x + 0.5); // Вимога 12: рекурсивна функція. Рекурсивний виклик із наступним значенням x.
}


int main(){
   cout << "Таблиця значень функції y = |x-2| + |x+1|" << endl;
   cout << "    x      y" << endl;
   cout << fixed << setprecision(1);


   table(-4);


   return 0;
}
