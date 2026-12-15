#include <cstdio>

int main() {
    int c = 0;
    char extra;
    char input[6];
    int result = scanf("%4[0-9]%c", input, &extra);
    if (result < 1 || result == 2 && extra != '\n') return 1;
    sscanf(input, "%d", &c);
    if (c < 0 || c > 65535) return 1;
    
    printf("%02X\n", c);

    int older_bite = (c >> 8) & 8;
    int younger_bite = c & 8;
    int control_bite = older_bite ^ younger_bite;
    printf("%02d", control_bite);


    return 0;
}