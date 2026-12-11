#include <iostream>
#include <climits>

using namespace std;

int main() {
    int n; cin >> n;

    // Критерій 6. в коді використаний одновимірний масив
    // Критерій 17. в коді використано вказівнки
    int *arr = new int[n];
    
    for (int i = 0; i < n; ++i) {
        int v; cin >> v;
        arr[i] = v;
    }

    int *arr1_start = new int[n];
    int *arr2_start = new int[n];
    int *arr1 = arr1_start;
    int *arr2 = arr2_start;
    int last1 = -1;
    int last2 = -1;

    bool success = true;
    for (int i = 0; i < n; ++i) {
        if (last1 == arr[i] && last2 == arr[i]) {
            success = false;
            // Критерій 11. в коді використано оператор break
            break;
        }
        if (last1 == arr[i]) {
            *(arr2++) = i; last2 = arr[i];
            // Критерій 11. в коді використано оператор continue
            continue;
        } 
        if (last2 == arr[i]) {
            *(arr1++) = i; last1 = arr[i];
            continue;
        }
        
        bool isFirst = true;
        int j = i + 1;
        // Критерій 9. в коді використано while цикл
        while (j < n) {
            if (last1 == arr[j]) break;
            else if (last2 == arr[j]) { isFirst = false; break; }
            ++j;
        }
        if (isFirst) { *(arr1++) = i; last1 = arr[i]; }
        else { *(arr2++) = i; last2 = arr[i]; } 
    }

    if (success) {
        cout << arr1 - arr1_start << '\n';
        for (int i = 0; i < arr1 - arr1_start; ++i) 
            cout << arr1_start[i] + 1<< " ";

        cout << "\n" << arr2 - arr2_start << '\n';
        for (int i = 0; i < arr2 - arr2_start; ++i)
            cout << arr2_start[i] + 1 << " ";
    }

    delete[] arr;
    delete[] arr1_start;
    delete[] arr2_start;

    return 0;
}