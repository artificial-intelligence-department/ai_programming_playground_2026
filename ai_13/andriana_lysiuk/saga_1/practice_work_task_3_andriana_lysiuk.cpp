#include <iostream>
#include <iomanip>

using namespace std;

int main(){
    double r1, r2;
    cout << "Обчислення опору електричного ланцюга" << endl;
    cout << "при послідовному з'єднанні елементів" << endl;
    cout << "Введіть початкові дані:" << endl;

    cout << "Величина першого опору (Ом) > ";
    cin >> r1;
    if(r1 < 0){
        cout << "Помилка: опір не може бути від'ємним" << endl;
        return 1;
    }

    cout << "Величина другого опору (Ом) > ";
    cin >> r2;
    if(r2 < 0){
        cout << "Помилка: опір не може бути від'ємним" << endl;
        return 1;
    }

    double r = r1 + r2;
    cout << "Опір ланцюга: " << fixed << setprecision(2) << r << " Ом" << endl;
    cout << endl;

    //вимога 4: цілочисельні константи для зберігання незмінних значень словника
    const int pages = 948;
    const int wordsPerPage = 30;
    const int lettersPerWord = 5;
    const int letterWidthMm = 2;

    int totalWords = pages * wordsPerPage;
    int totalLengthMm = totalWords * lettersPerWord * letterWidthMm;
    double totalLengthM = totalLengthMm / 1000.0;

    cout << "Кількість дарнаських слів у словнику: " << totalWords << endl;
    cout << "Довжина відрізка: " << totalLengthMm << " мм (" << setprecision(1) << totalLengthM << " м)" << endl;

    return 0;
}