#include <iostream>
using namespace std;

//12. Використано рекурсивну функцію для підрахунку купюр меншого номіналу
int rahunok(int n, int index, int kupyury[]) {
    if (n == 0 || index == 9) return 0;
    return (n / kupyury[index]) + rahunok(n % kupyury[index], index + 1, kupyury);
}

int main() {
    int n;
    cin >> n;
    int index=0;
    //6. Використано одновимірний масив для зберігання всіх номіналів купюр у порядку спадання
    int kupyury[9] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    cout << rahunok(n, index, kupyury) << endl;
    return 0;
}