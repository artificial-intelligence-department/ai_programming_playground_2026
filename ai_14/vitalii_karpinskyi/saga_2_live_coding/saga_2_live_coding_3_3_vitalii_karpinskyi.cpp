#include <cstdio>
#include <iostream>

using namespace std;

/*void search(int *wag, int *IDmin, int *IDmax, int n) {
    int min = 1001;
    int max = 0;
    for (int i = 0; i < n; i++) {
        if (wag[i] < min) {
            min = wag[i];
            *IDmin = wag[i]; 
        }
        if (wag[i] >= max) {
            max = wag[i];
            *IDmax = wag[i];
        }
    }
}
*/

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
        return 0;
    }
    char ddd = getchar();
    int *wag = new int[n];

    for (int i = 0; i < n; i++) {
        if(scanf(" %d", (wag + i)) != 1 || *(wag + i) < 1 || *(wag + i) > 1000) {
            return 0;
        }
    }



    int *IDmin = nullptr;
    int *IDmax = nullptr;

    int min = 1001;
    int max = 0;
    for (int i = 0; i < n; i++) {
        if (*(wag + i) < min) {
            min = wag[i];
            *IDmin = wag[i]; 
        }
        if (*(wag + i) >= max) {
            max = wag[i];
            *IDmax = wag[i];
        }
    }
    

    cout << *IDmin << " " << *IDmax << endl;

    delete[] wag;
    return 0;
}