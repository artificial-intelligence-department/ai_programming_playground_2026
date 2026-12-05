#include <iostream>
using namespace std;
struct Rectangle // 16. в коді використано свою структуру даних: Rectangle зберігає координати двох протилежних вершин однієї ділянки
{
    int x1, y1, x2, y2;
};
int bigger (int a, int b) // 13. в коді використано параметри та аргументи функції: функція отримує два числа і повертає більше з них
{
    if (a > b)
    {
        return a;
    }
    else
    {
        return b;
    }
}
int main() {
    Rectangle a, b;
    cin >> a.x1 >> a.y1 >> a.x2 >> a.y2;
    cin >> b.x1 >> b.y1 >> b.x2 >> b.y2;
    int x = bigger(a.x1, b.x1);
    int y = bigger(a.y1, b.y1);
    cout << x << " " << y;
    return 0;
}