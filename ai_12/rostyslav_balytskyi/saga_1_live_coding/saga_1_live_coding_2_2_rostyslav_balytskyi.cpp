#include <iostream>
using namespace std;

/* void CountMin ( int min, int p[10000]);
    for (int i = 0; i < n; i++){         
        for (int i = 0; i < n; i++) {
            min = p[i];
            if (p [i + 1] < p[i] ) {
                min = p [i+1];
            }
        }
    }

*/
int main() {

    int n;
/*   if (n < 1) {
        return 1;
    }
    if (n > 5000) {
        return 1;
    }
*/ 
    cin >> n;

    int p [10000];
    int discount = 0;
    for (int i = 0; i < n; i++) {
        cin >> p[i];
    } 

    int total = 0;

    for (int i = 0; i < n; i ++){
        total += p[i];
    }

    int min;
    for (int i = 0; i < n; i++) {
        min = p[i];
        if (p [i + 1] < p[i] ) {
            min = p [i+1];
        }
    }
    cout << min << endl; 
    return 0; 
}