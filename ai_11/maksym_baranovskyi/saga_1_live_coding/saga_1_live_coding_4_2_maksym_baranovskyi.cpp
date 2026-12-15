#include <iostream>
using namespace std;

int main(){

    int n;
    if(!(cin >> n) || n < 1 || n > 2000){
        cout << "Помилка" << endl;
        return 1;
    };
    int budget;
    if(!(cin >> budget) || budget < 1 || budget > 2 * 10000000){
        cout << "Помилка" << endl;
        return 1;
    };
    int prices[n];

    for(int i = 0; i < n; i++){
        cin >> prices[i];
    }

    if(n < 2){
        cout << "NO";
        return 0;
    }

    //Можна створити масив char в який зберігатимемо індекси i, j елементів, які вже враховані в суму та не можуть повторюватись
    //Потім перевіряти умову через цикл, чи є індекси вже в масиві, якщо сума більша
    //Макс. суму рахує правильно, падає на кількості
    int maxSum = 0;
    int count = 0;
    for(int i = 0; i < n; i+=2){
        for(int j = n - 1; j >= 0; j--){
            if(i != j){
                int sum = prices[i] + prices[j];
                if(sum > maxSum && sum <= budget){
                    maxSum = sum;
                    count = 1;
                }
                else if(sum = maxSum){
                    count++;
                }
            }
        }
    }
    if(count == 0){
        cout << "NO" << endl;
    }
    else {
        cout << maxSum << " " << count;
    }


    return 0;
}