#include <cstdio>

int main() {
    int h, y, m;
    scanf("%X %d %d", &h, &y, &m);

    int production_y = 2000 + ((h >> 16) & 0xFF); // 0001 1000 0000 0101 0000 1100
    int production_m = ((h >> 8) & 0xFF);
    int expiration_time = (h & 0xFF);

    printf("%02d.%4d\n", production_m, production_y);

    int expiration_y;
    int expiration_m;
        expiration_y = production_y + expiration_time / 12;
        expiration_m = production_m + (expiration_time % 12);  

    printf("%02d.%4d\n", expiration_m, expiration_y);

    if (y > expiration_y) {printf("EXPIRED\n");}
    else if (y == expiration_y) {
        if (expiration_m >= m) {printf("OK\n");}
        else {printf("EXPIRED\n");}
    }

    switch (m % 12) {
        case 1:
            printf("WINTER");
            break;
        case 2:
            printf("WINTER");
            break;
        case 3:
            printf("SPRING");
            break;
        case 4:
            printf("SPRING");
            break;
        case 5:
            printf("SPRING");
            break;
        case 6:
            printf("SUMMER");
            break;
        case 7:
            printf("SUMMER");
            break;
        case 8:
            printf("SUMMER");
            break;
        case 9:
            printf("AUTUMN");
            break;
        case 10:
            printf("AUTUMN");
            break;
        case 11:
            printf("AUTUMN");
            break;
        case 12: 
            printf("WINTER");
            break;
    }

    return 0;
}