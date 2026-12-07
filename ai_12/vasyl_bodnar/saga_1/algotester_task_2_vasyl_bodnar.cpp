#include <iostream>

using namespace std;

struct Pair{ // виконаний критерій 16: власна структура даних, пара двох сусідніх членів послідовності
    long long a;
    long long b;
};

Pair step(Pair p){
    return {p.b, p.a + p.b};
}

int main()
{
    long long n, a1, a2, go = 1;
    cin >> n >> a1 >> a2;
    if(n == 0 && a1 == 0){
        cout << 0;
        return 0;
    }
    else if(n == 0 && a1 > 0){
        cout << "+";
        return 0;
    }
    else if(n == 0 && a1 < 0){
        cout << "-";
        return 0;
    }
    if(n == 1 && a2 == 0){
        cout << 0;
        return 0;
    }
    else if(n == 1 && a2 > 0){
        cout << "+";
        return 0;
    }
    else if(n == 1 && a2 < 0){
        cout << "-";
        return 0;
    }
    if(a1 == 0 && a2 == 0){
        cout << 0;
        return 0;
    }
    else if(a1 >= 0 && a2 >= 0){
        cout << "+";
        return 0;
    }
    else if(a1 <= 0 && a2 <= 0){
        cout << "-";
        return 0;
    }
    else {
        Pair p = {a1, a2};
        do{ // виконаний критерій 8: do while, тіло виконується щонайменше раз, бо тут n >= 2
            p = step(p);
            go++;
            if(go < n){
                if(p.a >= 0 && p.b >= 0){
                    cout << "+";
                    return 0;
                }
                else if(p.a <= 0 && p.b <= 0){
                    cout << "-";
                    return 0;
                }
            }
        } while(go != n);
        if(p.b > 0){
            cout << "+";
            return 0;
        }
        else if(p.b == 0){
            cout << 0;
            return 0;
        }
        else if(p.b < 0){
            cout << "-";
            return 0;
        }
    }
}