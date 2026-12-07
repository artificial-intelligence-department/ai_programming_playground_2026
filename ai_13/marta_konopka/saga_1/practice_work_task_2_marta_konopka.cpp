#include <iostream>
using namespace std;

const int N = 10;
const int COORD = 2;

int main(){

    int first = 0;
    int second = 0;
    int third = 0;
    int fourth = 0;

    //Вимога 2: використана дійсна змінна для зберігання дробових координат
    //Вимога 7: використаний двовимірний масив для зберігання пар координат
    float arr[N][COORD];

    cout << "Введіть координати: " << endl;

    for (int i = 0; i < N; i++){

        cin >> arr[i][0] >> arr[i][1];
         
        // Вимога 5: використано умовні оператори та розгалуження для визначення чверті, пошуку максимуму та виведення результату
        if (arr[i][0] > 0 && arr[i][1] > 0){
            first++;
        }
        else if (arr[i][0] < 0 && arr[i][1] > 0){
            second++;
        }
        else if (arr[i][0] < 0 && arr[i][1] < 0){
            third++;
        }
        else if (arr[i][0] > 0 && arr[i][1] < 0){
            fourth++;
        }
    }

    int maxcount = first;

    if (second > maxcount){
        maxcount = second;
    }
    if (third > maxcount){
        maxcount = third;
    }
    if (fourth > maxcount){
        maxcount = fourth;
    }

    if (maxcount == 0){
        cout << "Всередині чвертей немає жодної точки" << endl;
    }
    else{
        if (maxcount == first){
            cout << "Найбільше точок: " << maxcount << " - в першій чверті" << endl;
        }
        if (maxcount == second){
            cout << "Найбільше точок: " << maxcount << " - в другій чверті" << endl;
        }
        if (maxcount == third){
            cout << "Найбільше точок: " << maxcount << " - в третій чверті" << endl;
        }
        if (maxcount == fourth){
            cout << "Найбільше точок: " << maxcount << " - в четвертій чверті" << endl;
        }
    }

    return 0;
}