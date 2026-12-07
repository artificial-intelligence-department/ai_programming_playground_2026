#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

int main() {

    string s;

    cout << "Введіть послідовність позитивних чисел через пробіл: ";
    getline(cin, s);

    char mas[10000];
    double sum = 0;
    int count = 0;
    double x = 0;

    strcpy(mas, s.c_str());

    // 17. В коді використано вказівники: token вказує на початок поточного слова в масиві mas
    char *token = strtok(mas, " ");

    // 9. В коді використаний цикл while, адже кількість слів заздалегідь невідома
    while (token != nullptr) {
        sscanf(token, "%lf", &x);   

        if (x > 0) {
            sum += x;
            count++;
        }
        token = strtok(nullptr, " ");
    }

    if (count > 0) {
        double res = sum / count;
        cout << "Сума: " << sum << endl;
        cout << "Середнє арифметичне: " << res;
    } else {
        cout << "Позитивних чисел не введено.";
    }
    return 0;
}