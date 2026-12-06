/* Завдання 4 (Practice Work)
Виконав: Андрій Сукач  Група: СШІ-14
Варіант: 22*/
#include <iostream>
#include <cmath>

using namespace std;

int main(){
    int n;
    cout << "Введіть кількість членів ряду>  ";
    cin >> n;

    if (n < 1 || n > 10000){
        cout << "має бути більша за 0 і меншою за 10000" << endl;
        return 1;
    }

    double a[10001];//6. в коді використаний одновимірний масив для збереження всіх членів ряду
    int sign = 1;
    for (int i = 0; i < n; i++){
        a[i] = (1.0 * sign) / (2 * i + 1);
        sign = sign*(-1);
    }


    double sum = 0;
     for (int i = 0; i < n; i++){
        sum = sum + a[i];
    }

    if (sum > acos(-1)/4){
        cout << "Сума більша за π/4. (" << sum << " > "<< acos(-1)/4 <<")" << endl;
    } else if (sum == acos(-1)/4) {
        cout << "Сума дорівнює π/4. (" << sum << " = "<< acos(-1)/4 <<")" << endl;
        } else if (sum < acos(-1)/4) {
        cout << "Сума менша ніж π/4. (" << sum << " < "<< acos(-1)/4 <<")" << endl;
        }

        return 0;
}