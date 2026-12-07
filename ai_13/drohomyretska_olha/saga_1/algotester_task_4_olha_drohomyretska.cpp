#include <iostream>
using namespace std;

//Критерій 16 - власна структура зберігає результат перевірки покупок
struct Result {
    int oddCount;
    int oddIndex;
};
//Критерій 17 - вказівник result дозволяє змінювати результат із main
void checkPurchases(int prices[], int n, Result *result) {
    for (int i = 0; i < n; i++) {
        //Критерій 11 - continue пропускає парні ціни
        if (prices[i] % 2 == 0) {
            continue;
            }
            result->oddCount++;
            result->oddIndex = i;
            if (result->oddCount > 1) {
                break;
            }
        }
    }
    int main () {
        int n;
        cin >> n;
        int prices[100000];
        for (int i = 0; i < n; i++) {
            cin >> prices[i];
        }
        Result result = {0, -1};
        checkPurchases(prices, n, &result);
        if (result.oddCount != 1) {
            cout << "NO\n";
            return 0;
        } 
            cout << "YES\n";
            cout<< prices[result.oddIndex];
            for (int i = 0; i < n; i++) {
                if (i == result.oddIndex) {
                    continue;
                }
                cout << ' ' << prices[i];
        }
        cout << '\n';
        return 0;
}