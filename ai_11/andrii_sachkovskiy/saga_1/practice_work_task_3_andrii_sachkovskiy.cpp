// Andrii Sachkovskyi AI-11 Task 3 variant 15
#include <iostream>
#include <iomanip>

using namespace std;
int main(){
    cout << "Обчислення об'єму паралелепіпеда." << endl;
    cout << "Введіть в одному рядку довжину, ширину і висоту паралелепіпеда (в сантиметрах)." << endl;
    cout << "Числа розділяйте пропусками." << endl;
    cout << "Після введення останнього числа натисніть <Enter> ";
    // дійсні змінні double: розміри й об'єм дробові, потрібна подвійна точність
    double length, width, height;
    // оператори введення cin і виведення cout: користувач вводить дані, програма показує результат
    cin >> length >> width >> height;
    if (cin.fail() || length <= 0 || width <= 0 || height <= 0){
        cout << "Помилка: розміри мають бути додатними числами." << endl;
    }
    else {
        double volume = length * width * height;
        cout << "Об'єм паралелепіпеда " << fixed << setprecision(2) << volume << " см.куб." << endl;

        cout << endl;
        cout << "Обчислення вартості покупки, що складається з помідорів, огірків і декількох пучків кропу." << endl;
        cout << "Введіть початкові дані:" << endl;
        double tomatoPrice, tomatoWeight;
        double cucumberPrice, cucumberWeight;
        double dillPrice;
        int dillCount;
        cout << "Ціна помідорів (грн. за кг) > ";
        cin >> tomatoPrice;
        cout << "Вага помідорів (кг) > ";
        cin >> tomatoWeight;
        cout << "Ціна огірків (грн. за кг) > ";
        cin >> cucumberPrice;
        cout << "Вага огірків (кг) > ";
        cin >> cucumberWeight;
        cout << "Ціна одного пучка кропу (грн.) > ";
        cin >> dillPrice;
        cout << "Кількість пучків кропу > ";
        cin >> dillCount;
        if (cin.fail() || tomatoPrice < 0 || tomatoWeight < 0 || cucumberPrice < 0 || cucumberWeight < 0 || dillPrice < 0 || dillCount < 0){
            cout << "Помилка: ціни, вага і кількість не можуть бути від'ємними." << endl;
        }
        else {
            double total = tomatoPrice * tomatoWeight + cucumberPrice * cucumberWeight + dillPrice * dillCount;
            cout << "Вартість покупки: " << total << " грн." << endl;
        }
    }
}