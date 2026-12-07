#include <iostream>
using namespace std;

int main() {
 
    int n, sum = 0, time_cf = 1, k = 0; 
    do{  // Критерій 8: цикл do while - повторюємо ввід, поки n не стане додатним
        cout << "Введіть кількість членів ряду n (n > 0): ";  
        cin >> n;
    }while(n <= 0);
  
    while(true){   // Критерій 9: цикл while - додавання n членів ряду
        if(k == n) break;
        sum += time_cf;
        time_cf += 2;
        k++;
    }
    cout << "Сума перших " << n << " членів ряду = " << sum << endl;
    return 0;
}