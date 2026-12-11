#include <iostream>
#include <cmath>
#include <iomanip>
#include <cstdio>
using namespace std;

int main() {

    double x1, y1, x2, y2, x3, y3;

    // 15. В коді використано оператори введення та виведення даних:
    // cin/cout у першій частині, scanf/printf у другій
    cout << "x1,y1 > ";
    cin >> x1 >> y1;
    cout << "x2,y2 > ";
    cin >> x2 >> y2;
    cout << "x3,y3 > ";
    cin >> x3 >> y3;

    double a12 = sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2));
    double a23 = sqrt(pow((x3 - x2), 2) + pow((y3 - y2), 2));
    double a13 = sqrt(pow((x3 - x1), 2) + pow((y3 - y1), 2));

    double p = (a12 + a23 + a13) / 2.0;

    double S = sqrt(p * (p - a12) * (p - a23) * (p - a13));

    cout << fixed << setprecision(2);
    cout << "Площа трикутника: " << S << " кв.см.";
    cout << endl << endl;






    printf ("Обчислення вартості покупки\n\n");


    // 2. В коді використана дійсна змінна (float): ціна це дробове число
    int P, N;
    float priceP, priceN;

    printf ("Введіть кількість олівців: ");
    scanf( "%d", &P);
    printf ("Введіть кількість зошитів: ");
    scanf( "%d", &N);
    printf ("Введіть вартість олівця: ");
    scanf( "%f", &priceP);
    printf ("Введіть вартість зошита ");
    scanf( "%f", &priceN);

    double res = P * priceP + N * priceN;

    printf ("Вартість покупки: %.2f", res);

    return 0;

}
