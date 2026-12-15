#include <iostream>
using namespace std;
const int num[9] = {1, 2, 3, 5, 7, 11, 13, 17, 19};

int NSD(int *arr, int n){
    int nsd = 1;
   /* for(int i = 0; i < n-1; i++){
        for(int j = 0; j < n; j++){
            if(arr[i] % num[j] == 0 && arr[i+1] % num[j] == 0){
                nsd *= num[j];

            }
        }
    } */
    int i = 0;
    if(arr[0] % num[i] == 0 && arr[1] % num[i] == 0){
        nsd *= num[i];
    }
    return nsd * NSD(arr, n-1);
}

/* через рекурсію шукаєм хочаб якийсь дільник для двох чисел, потім порівнюємо новий знайдений 
дільник з попереднім. Відповідно якщо новий більше записуємо його і перевіряємо так далі
Потім ділимо кількість кожного з наборів на знайдений нсд */


int main(){
    int n;
    cin >> n;
    if(cin.fail() || n < 1 || n > 100) return 0;

    int* arr = new int[n];
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }





    delete[] arr;
    return 0;
}