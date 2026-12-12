// Зуби, Челяда Андрій, ШІ-13

#include <iostream>

using namespace std;

int main(){
    int n, k;
    cin >> n >> k;
    int record = 0;
    int current = 0;
    //Вимога 6: використаний одновимірний масив - зберігаємо зуби
    //Вимога 17: використано вказівники - масив динамічний, бо n відомо тільки після введення
    int* arr = new int[n];
    for(int i = 0; i < n; i++){
        cin >> arr[i];
        if(arr[i] >= k){
            current++;
        }
        else{
            current = 0;
        }
        if(current > record){
            record = current;
        }
    }

    cout << record << endl;

    delete[] arr;
    return 0;
}
