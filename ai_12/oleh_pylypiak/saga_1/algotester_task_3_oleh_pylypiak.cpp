#include <iostream>
using namespace std;

//16. Використано власну структуру даних. Parkan зберігає довжину n, кроки фарбування b і y та кількість змін кольору zminy
struct Parkan {
    long long n;
    long long b;
    long long y;
    long long zminy;
};

long long nsd(long long x, long long y) {
    while (y != 0) {
        long long t = x % y;
        x = y;
        y = t;
    }
    return x;
}

//17. Використано вказівники. ptr передається у функцію для запису відповіді в структуру
void porahuvatyZminy(Parkan* ptr) {
    long long n = ptr->n;
    long long b = ptr->b;
    long long y = ptr->y;
    long long blueChanges = (n - 1) / b;
    long long yellowChanges = (n - 1) / y;
    long long g = nsd(b, y);
    long long b1 = b / g;
    long long bothChanges = 0;
    if (b1 <= (n - 1) / y) {
        long long nsk = b1 * y;
        bothChanges = (n - 1) / nsk;
    }
    ptr->zminy = blueChanges + yellowChanges - bothChanges;
}

int main() {
    Parkan data;
    cin >> data.n >> data.b >> data.y;
    porahuvatyZminy(&data);
    cout << data.zminy << endl;
    return 0;
}