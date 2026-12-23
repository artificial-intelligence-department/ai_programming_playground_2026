
#include <iostream>

using namespace std;

int main() {

    int N, M;
    cout << "Введи кількість магазинів та днів: " << endl;

    do {
        cin >> N >> M;
        if (N <= 0 || M <= 0) {
            cout << "Помилка. Введи додатнє значення." << endl;
        } 
    } while (N <= 0 || M <= 0);

    int **sales = new int*[N];
    for (int i = 0; i < N; i++) {
        sales[i] = new int[M];
    }

    for (int j = 0; j < N; j++) {
        for (int p = 0; p < M; p++) {
            cout << "магазин " << j + 1 << ", день " << p + 1 << ": ";
            cin >> sales[j][p];
        }
    }

    int *StoreSum = new int[N];
    for (int q = 0; q < N; q++) {
        StoreSum[q] = 0;
    }

    for (int j = 0; j < N; j++) {
        for (int p = 0; p < M; p++) {
            StoreSum[j] += sales[j][p];
        }
    }

    int maxStore = 0; 
    int maxSum = StoreSum[0];
    for (int j = 0; j < N; j++) {
       if (StoreSum[j] > maxSum) {
        maxSum = StoreSum[j];
        maxStore = j;
       }
       
    }

    int *DaySum = new int[M];
    for (int p = 0; p < M; p++) {
        DaySum[p] = 0;
    }

    for (int j = 0; j < N; j++) {
        for (int p = 0; p < M; p++) {
          DaySum[p] += sales[j][p];
        }
    }

    int maxDay = 0;
    int maxDaySum = DaySum[0];
        for (int p = 0; p < M; p++) {
            if (DaySum[p] > maxDaySum) {
                maxDaySum = DaySum[p];
                maxDay = p;
        }
    }

    for (int j = 0; j < N; j++) {
        cout << "Магазин " << j + 1 << ": " << StoreSum[j] << endl;
    }

    for (int p = 0; p < M; p++) {
          cout << "День " << p + 1 << ": " << DaySum[p] << endl;
    }

    cout << "Магазин з найбільшою кількістю продажів: " << maxStore + 1 << endl;
    cout << "День з найбільшою кількістю продажів: " << maxDay + 1 << endl;

    for (int i = 0; i < N; i++) {
        delete[] sales[i];
    }
    delete[] sales;
    delete[] StoreSum;
    delete[] DaySum;


return 0;

}
