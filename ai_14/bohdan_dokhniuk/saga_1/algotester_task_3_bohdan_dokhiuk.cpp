#include <iostream>
using namespace std;
//використання структури 
struct Numbers {
    int a, b, c;
};

bool isEnough(Numbers* p) {
    return (p->a + p->b > p->c);
}

int main() {
    Numbers data;
    //використання вказівників
    Numbers* ptr = &data;

    cin >> ptr->a >> ptr->b >> ptr->c;

    if (isEnough(ptr)) cout << "YES\n";
    else cout << "NO\n";

    return 0;
}