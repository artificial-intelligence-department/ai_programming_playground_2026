#include <iostream>
using namespace std;

void findMinofGroup(int i, int* a){
        int min = a[i];
        int n = 2;
        i--;
        while (n > 0){
                if (a[i] < min) min = a[i];
                n--;
        }
        return min;
}




int main(){
        const int MAXN = 100;
        int n;
        if (!(cin >> n)) return 0;
        if (n < 1 || n > 5000) return 0;
        int a[MAXN];
        for (int i = 0; i < n; i++){
                cin >> a[i];
        }
        int sum = 0;
        for (int i = 0; i < n; i++){
                sum += a[i];
        }
        cout << sum << endl;
        findMinofGroup(int i, int* a);
}