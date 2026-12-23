#include <iostream>
#include <cstdio>

using namespace std;

void search (int *arr, int min, int max, int n){
    for ( int i = 0; i < n-1; i++){
        if (arr[i] < arr[i+1]){
            min = arr[i];
        }
    }
    printf ("%d", min);
}

int main() {
    int n = 0;
    int min = 0;
    int max = 0;
    scanf("%d", &n);
    if ( cin.fail() || n < 1 || n > 1000){
        cin.clear();
        cin.ignore(10000, '\n');
        return 1;
    }
    int *arr = new int [n];
    for (int i = 0; i < n; i++){
        scanf("%c", arr[i]);
        if (cin.fail() || arr[i] < 1 || arr[i] > 1000){
            cin.clear();
            cin.ignore(10000, '\n');
            return 1;
        }
    }

    search(arr, min, max, n);

    delete [] arr;

    return 0;
}