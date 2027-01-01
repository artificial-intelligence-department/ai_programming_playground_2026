#include <cstdio>

int main() {
    int y = 0;
    int m = 0;
    unsigned int h = 0;
    char extra;

    int result = scanf("%X %d %d%c", &h, &y, &m, &extra);

    if (result != 3 && (result != 4 || (extra != '\n' && extra != ' ' && extra != 't'))) {
        return 1;
    }

    if (y < 2000 || y > 2300 || m < 1 || m > 12) {
        return 1;
    }

    int prod_month = (h >> 8) & 0xFF;
    int prod_year = 2000 + ((h >> 16) & 0xFF);
    int shelf_time = h & 0xFF;

    if (prod_month < 1 || prod_month > 12) {
        return 1;
    }

    int prod_months = prod_year * 12 + (prod_month - 1);
    int exp_months = prod_months + shelf_time;

    int exp_year = exp_months / 12;
    int exp_month = (exp_months % 12) + 1;

    int current_months = y * 12 + (m - 1);

    printf("%02d.%d\n", prod_month, prod_year);
    printf("%02d.%d\n", exp_month, exp_year);

    if (current_months <= exp_months) {
        printf("OK\n");
    }

    else {
        printf("EXPIRED\n");
    }

    switch (prod_month) {
        case 12:
        case 1:
        case 2:
            printf("WINTER");
            break;
        case 3:
        case 4:
        case 5:
            printf("SPRING");
            break;
        case 6:
        case 7:
        case 8:
            printf("SUMMER");
            break;
        case 9:
        case 10:
        case 11:
            printf("AUTUMN");
            break;
    }

    return 0;
}