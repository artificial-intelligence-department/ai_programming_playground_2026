// Кумедні паролі

#include <iostream>
#include <string>

using namespace std;

void printPassword(const char* name, int left, int right) {    // рекурсивна функція; параметри: вказівник на рядок name та індекси left, right
    if (left > right) {    // умова завершення рекурсії
        return;
    }

    cout << name[left];    // вказівник/масив символів: звернення до символу за індексом

    if (left != right) {
        cout << name[right];
    }

    printPassword(name, left + 1, right - 1);    // рекурсивний виклик з аргументами left + 1 та right - 1
}

int main() {
    string s;

    if (!(cin >> s) || s.length() > 10) {
        return 1;
    }

    const char* name = s.c_str();    // вказівник на масив символів рядка


    printPassword(name, 0, int(s.length()) - 1);    // передача аргументів у функцію

    cout << endl;

    return 0;
}
