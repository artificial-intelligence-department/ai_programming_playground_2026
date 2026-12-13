#include <iostream>
using namespace std;


int main(){
   // Вимога 3: дійсна змінна типу double (подвійна точність).
   // Використана для збереження дробових значень аргументів і результатів обчислень.
   double a, x, y;
   double b = 1.2;


   for (a = 1; a <= 2; a += 0.5){
       for (x = 0; x <= 1; x += 0.2){
           y = (4 * a * x * x + 37 * x + b) / (a - 0.5);


           cout << "a = " << a << "  x = " << x
                << "  y = " << y << endl;
       }
   }


   return 0;
}
