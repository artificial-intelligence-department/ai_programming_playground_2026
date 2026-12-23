#include <cstdio>
#include <cstdlib>

using namespace std;

unsigned read_hex(unsigned min, unsigned max) {
    unsigned value;
    int is_ok = scanf("%X", &value);
    if (is_ok != 1 || value < min || value > max) exit(1);
    return value;
}


int get_shell(long long num) {
    return num / (256 * 256 * 256);
}

int book_number(long long num) {
    return (num / (256 * 256)) % 256;
}

int price_in_kops(long long num) {
    return num % (256 * 256);
}



int main() {
    unsigned num{read_hex(0, 0xFFFFFFFF)};

    printf("%d %d\n", get_shell(num), book_number(num));
    printf("%.02f\n%.02f\n", price_in_kops(num) / 100.0, price_in_kops(num) / 100.0 * book_number(num));

    int price = price_in_kops(num) / 10000;

    switch (price) {
        case 0: printf("CHEAP\n"); break;
        case 1: printf("MEDIUM\n"); break;
        case 2: printf("MEDIUM\n"); break;
        case 3: printf("PREMIUM\n"); break;
        case 4: printf("PREMIUM\n"); break;
        case 5: printf("PREMIUM\n"); break;
        default: printf("LUXURY\n"); break;
    }
}