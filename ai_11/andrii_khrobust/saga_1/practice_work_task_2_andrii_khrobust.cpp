#include <iostream>
#include <cmath>
using namespace std;

int main() {
   double y,h;
   int count=0;//критерій №1 цілочисельна змінна
   h=0.1;
   double x=0.3;
   do {//критерій №8 цикл do while для підрахунку дял різних варіантів х
      y=cos(pow(x,2))*exp(-x);
      if(y<0){//критерій №5 розгалуження для підрахунку кількості від'ємних у
         count++;
      }
      x=x+h;
   } while(x<=5);
   cout<<count;
   return 0;
}