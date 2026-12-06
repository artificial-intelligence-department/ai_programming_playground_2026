// variant 1
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    //Вимога 4: використана цілочисельна константа (const int) - грамів у кілограмі
    const int GRAMS_IN_KG = 1000;

    double length;
    //Вимога 8: використаний do while цикл - питаємо поки не введуть додатне число
    do{
        cout << "Введіть довжину (см) : ";
        cin >> length;
        if(length <= 0){
            cout << "Недопустиме значення довжини, спробуйте ще раз" << endl;
        }
    }while(length <= 0);

    double width;
    do{
        cout << "Введіть ширину (см) : ";
        cin >> width;
        if(width <= 0){
            cout << "Недопустиме значення ширини, спробуйте ще раз" << endl;
        }
    }while(width <= 0);

    double height;
    do{
        cout << "Введіть висоту (см) : ";
        cin >> height;
        if(height <= 0){
            cout << "Недопустиме значення висоти, спробуйте ще раз" << endl;
        }
    }while(height <= 0);

    double V = length * width * height;
    cout << fixed << setprecision(2) << "V = " << V << " куб.см" << endl;
    
    double weigth;
    do{
        cout << "Введіть вагу у фунтах : ";
        cin >> weigth;
        if(weigth <= 0){
            cout << "Недопустиме значення ваги, спробуйте ще раз" << endl;
        }
    }while(weigth <= 0);

    //Вимога 2: використана дійсна змінна (float) - вага в кг
    float KG = (weigth * 405.9) / GRAMS_IN_KG;
    cout << fixed << setprecision(2) << "Вага у кг складає : " << KG << endl;

    return 0;
}
