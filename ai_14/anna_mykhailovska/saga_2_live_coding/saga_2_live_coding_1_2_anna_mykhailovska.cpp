#include <iostream>

using namespace std;

int a, b, m, n;

int tablets(int n){
    if (n == 1) {
        return a;    
    }

    if (n == 2) {
        return b;    
    }
    
    int t =  tablets(n - 1) + tablets(n - 2);

    if (t > m){
        return m;
    }

    return t;   
}

int main(){
    cin >> a >> b >> m >> n;

    if (n < 1 || n > 30){
        cout << "Помилка: введено некоректну кількість днів";
        return 1;
    }

    if (a < 1 || b < 1 || a > m || b > m){
        cout << "Помилка: введено некоректну кількість початкових таблеток";
        return 1;
    }

    if (m > 1000){
        cout << "Помилка: введено некоректну дозу";
        return 1;
    }

    int total = 0;
    int dayM = 0;

    for (int i = 1; i <= n; i ++){
        int dayDosa = tablets(i);
        total = total + dayDosa;

        if (dayM == 0 && dayDosa == m){
            dayM = i;
        }
    }

    cout << tablets(n) << endl;
    cout << total << endl;
    cout << dayM << endl;

    return 0;
}