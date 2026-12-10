#include <iostream>
using namespace std;

int main() {
   cout<<"-Обчислення опору двух послідовно з'єднаних ланцюгів.-"<<endl;
   double R1,R2;
   cout<<"Величина першого опору (Ом) >";
   cin>>R1;//критерій №15 оператори виведення та введення даних для вводу і виводу
   cout<<"Величина другого опору (Ом)>";
   cin>>R2;
   cout<<"Опір ланцюга: "<<R1+R2<<" Ом"<<endl;
   cout<<"-дарнасько-англійський словник-"<<endl;
   const int a= 948;//критерій №4 цілочисельна константа
   const int b=30;
   const int c=5;
   const double d =0.002;
   int words=a*b;
   double length=a*b*c*d;
   cout<<"слів: "<<words<<endl<<"довжина: "<<length<<" метрів";
   
    return 0;
}