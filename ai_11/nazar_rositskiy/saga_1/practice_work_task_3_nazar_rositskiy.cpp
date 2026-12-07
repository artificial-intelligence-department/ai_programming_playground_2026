#include <iostream>
#include <cmath>

using namespace std;


//в коді використано свою структуру даних(для зберігання даних про трикутник)
struct Triangle{
    //в коді використана як мінімум одна дійсна змінна(для зберігання сторін та кута трикутни)
    float a;
    float b;
    float alpha;
}; 

int main(){
    
    Triangle abc;
    //в коді використано оператори виведення та введення даних(для комунікації з користувачем)
    cout << "Введіть (через пропуск) довжини двох сторін (см) трикутника > ";
    cin >> abc.a >> abc.b;
    if(cin.fail()){
        return 0;
    }
    cout << "Введіть величину кута між сторонами трикутника > ";
    cin >> abc.alpha;
    if(cin.fail()){
        return 0;
    }
    double rad = abc.alpha/180*M_PI;
    cout << "Площа трикутника: " << abc.a * abc.b * sin(rad) / 2 << endl;


    double H,B,S;
    cout << "Болти і яшик" << endl;
    cout << "введіть розміри ящика через пробіл ";
    cin >> H >> B >> S;
    if(cin.fail()){
        return 0;
    }
    cout << "Кількість: " << (H * B * S) / 0.000002;
    

}