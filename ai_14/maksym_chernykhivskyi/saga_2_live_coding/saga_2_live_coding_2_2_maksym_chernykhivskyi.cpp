#include <iostream>

using namespace std;

int main() {
    int n;
    while (!(cin >> n) || n < 1 || n > 2000) {
        cout << "Помилка введення даних" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    
    int L;
    while (!(cin >> L) || L < 1 || L > 1000000) {
        cout << "Помилка введення даних" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int *arr = new int[n];
    for (int i = 0; i < n; i++) {
        while (!(cin >> arr[i]) || arr[i] < 1 || arr[i] > 10000) {
            cout << "Помилка введення даних" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    int index = 0;
    int max = -1;
    int max_len = 0;
    
    for (int i = 0; i < n; i++) {
        int sum = arr[i];
        for (int j = i + 1; j < n; j++) {
            
            if (sum >= L) {
                if (sum > L) {
                    break;
                }
                if (max < j - i) {
                    max = j - i;
                    index = i;
                }
                if (max_len < sum) {
                    max_len = sum;
                    sum = 0;
                    break;
                }
            }
            sum += arr[j];
        }
    }
    if (max == -1) {
        cout << "0 0" << endl;
    } else {
        cout << max << " " << (index + 1) << endl;
    }
    cout << max_len;

    // У прикладі 3 (5 7  6 1 1 1 4) пише: " У третьому прикладі книга 6 не вміщується в 7 міліметрів разом із
    // попередньою, а найдовший відрізок 1 1 1 4 починається з другої книги.", хоча 6 + 1 = 7 і ніби має вміщатись,
    // враховуючи що очікуваний вивід має таку ж довжину і вказано, що "Якщо відрізків з найбільшою кількістю книг
    // кілька, виведіть той, що починається раніше."

    delete[] arr;
    return 0;
}