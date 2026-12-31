#include <iostream>
#include <cmath>

using namespace std;

int const MAX = 9999999;

int main(){
    int n, p;
    cin >> n >> p;
    if(cin.fail()){
        if(p < 0 || p > 1000000){
            cout << "Неприпустимий ввід (p (початковa точкa) повинно бути цілим числом в межах від 1 до 10^6)";
        }else if(n < 1 || n > 1000){
            cout << "Неприпустимий ввід (n (кількість адрес) повинно бути цілим числом в межах від 1 до 1000)";
        } else{
            cout << "Неприпустимий ввід (Потрібно ввести 2 числа через пробіл)";
        }
        return 0;
    }
    if(cin.peek() != 10){
        cout << "Неприпустимий ввід (Потрібно ввести 2 числа через пробіл)";
        return 0;
    }
    if(n < 1 || n > 1000){
        cout << "Неприпустимий ввід (n (кількість адрес) повинно бути в межах від 1 до 1000)";
        return 0;
    }
    if(p < 0 || p > 1000000){
        cout << "Неприпустимий ввід (p (початковa точкa) повинно бути в межах від 1 до 10^6)";
        return 0;
    }
    int a[n];
    bool isVisited[n];
    for(int i = 0; i < n; i++){
        cin >> a[i];
        if((cin.peek() != 10 && cin.peek() != 32) || cin.fail()){
            cout << "Неприпустимий ввід (Потрібно ввести рядок з n чисел через пробіл)";
            return 0;
        }
        isVisited[i] = 0;
    }
    int sum = 0;

    for(int i = 0; i < n; i++){
        int min = MAX;
        int newpos;
        int newindex;

        for(int j = 0; j < n; j++){
            if((abs(a[j] - p) < min) && !isVisited[j]){
                min = abs(a[j] - p);
                newpos = a[j];
                newindex = j;
            }
        }

        sum = sum + abs(a[newindex] - p);
        isVisited[newindex] = 1;
        p = newpos;
        cout << newindex + 1 << " ";
    }
    cout << endl << sum;
}