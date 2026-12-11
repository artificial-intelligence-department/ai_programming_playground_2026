#include <iostream>
#include <iomanip>
using namespace std;

// рекурсивна функція, викликає сама себе щоб піднести до степеня (критерій 12)
int power(int base, int exp) {
    if (exp == 0) return 1;
    return base * power(base, exp - 1);
}

int main() {
    cout << "Таблиця квадратів перших п'яти непарних чисел." << endl;
    cout << "---------------" << endl;
    cout << "| " << setw(4) << "n" << " | " << setw(4) << "n^2" << " |" << endl;
    cout << "---------------" << endl;

    for (int i = 1; i <= 5; i++) {
        int n = 2 * i - 1;
        cout << "| " << setw(4) << n << " | " << setw(4) << power(n, 2) << " |" << endl;
    }
    cout << "---------------" << endl;

    return 0;
}