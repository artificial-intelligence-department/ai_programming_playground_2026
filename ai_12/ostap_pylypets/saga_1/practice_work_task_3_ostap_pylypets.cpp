//variant 15
#include <iostream>
#include <iomanip>
using namespace std;

// Умова 16: своя структура даних — описує паралелепіпед через довжину, ширину та висоту
struct Box {
    double length;
    double width;
    double height;
};
// Умова 13: параметри та аргументи функції — приймає вказівник на структуру Box і повертає об'єм
double volume(const Box* box){
    return box->length * box->width * box->height;
}
int main(){
    cout << "Обчислення об'єму паралелепіпеда." << endl;
    Box b{0, 0, 0};

    // Умова 8: do while цикл — запит розмірів виконується мінімум один раз і повторюється при помилці вводу
    do {
        cout << "Введіть в одному рядку довжину, ширину і висоту (см) > ";
        cin >> b.length >> b.width >> b.height;
        if (b.length <= 0 || b.width <= 0 || b.height <= 0){
            cout << "Помилка: усі розміри мають бути додатними." << endl;
        }
    } while (b.length <= 0 || b.width <= 0 || b.height <= 0);

    // Умова 17: вказівники — зберігає адресу структури b для передачі у функцію без копіювання
    Box* pBox = &b;
    double vol = volume(pBox);

    cout << fixed << setprecision(2);
    cout << "Об'єм паралелепіпеда: " << vol << " см.куб." << endl << endl;

    cout << "Обчислення вартості покупки (помідори, огірки, кріп)." << endl;
    double tomatoPrice = 0, tomatoWeight = 0;
    double cucumberPrice = 0, cucumberWeight = 0;
    double dillPrice = 0;
    int dillBunches = 0;

    cout << "Ціна помідорів (грн/кг) та вага (кг) > ";
    cin >> tomatoPrice >> tomatoWeight;
    cout << "Ціна огірків (грн/кг) та вага (кг) > ";
    cin >> cucumberPrice >> cucumberWeight;
    cout << "Ціна пучка кропу (грн) та кількість пучків > ";
    cin >> dillPrice >> dillBunches;

    double totalCost = tomatoPrice * tomatoWeight + cucumberPrice * cucumberWeight + dillPrice * dillBunches;
    cout << "Вартість покупки: " << totalCost << " грн." << endl;

    return 0;
}