    #include <cstdio>

    using namespace std;

    int main() {
        int c;
        scanf("%d", &c);
        printf("%X\n", c);

        int c1 = c>>8;
        printf("%d\n", c1);

        int c2 = c & 0xFF;
        printf("%d\n", c2);

        return 0;
    }
