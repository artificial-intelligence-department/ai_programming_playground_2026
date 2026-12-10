// Andrii Sachkovskyi AI-11 Task 4 variant 5
#include <iostream>
using namespace std;
int main(){
int n;
cin >> n ;
if (cin.fail() || n < 1){
cout << "Помилка: n має бути натуральним числом." << endl;
}
else {
int suma = 0 ;
int i = 0 ;
// цикл do while: додає до суми числа від 1 до n
do 
{
suma += i;
i++;
}
while(i<=n); 
cout<<suma;
}
}