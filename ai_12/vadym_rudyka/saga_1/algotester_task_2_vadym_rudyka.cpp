// Тренер слонів
#include <iostream>

using namespace std;

int main(){
    int n;
    cin >> n;

    int *arr = new int[n]; // вказівник на динамічний масив (критерій 17)
    int max = 0;
    int min = 0;

    for (int i = 0; i<n; i++){
        cin >> arr[i]; // arr це одновимірний масив, тут зберігаємо всі числа (критерій 6)
    }

    for (int i = 0; i<n; i++){
        if (arr[max]<arr[i]){
            max = i;
        }
        if (arr[min]>arr[i]){
            min = i;
        }
    }
    
    cout << arr[max] - arr[min];
    delete[] arr;
    return 0;
}