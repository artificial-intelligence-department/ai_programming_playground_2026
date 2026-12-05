#include <iostream>

using namespace std;

struct Penguin {                                        // Критерій 16 - в коді використано свою структуру даних , для угрупування всіх даних в одній структурі
    long long l;
    long long w;
    long long u;
    long long d;
};

bool can(Penguin* p) {                                  // Критерій 13 - параметр та аргументи функції: p це параметр, а у виклику can(p) передається аргумент
    if (p->w >= p->l && p->u + p->d >= p->l) {
        return true;
    }
    else {
        return false;
    }
}

int main() {

    Penguin penguin;
    Penguin* p = &penguin;                              // Критерій 17 - вказівник p зберігає адресу структури penguin, поля доступні через стрілочку

    cin >> p->l >> p->w >> p->u >> p->d;

    if (can(p)) {                                                       // Критерій 5 - в коді використані умовні оператори та розгалуження, для умов
        cout << "Three times Sex on the Beach, please!" << endl;
    }
    else {
        cout << "Forget about the cocktails, man!" << endl;
    }

    return 0;
}
