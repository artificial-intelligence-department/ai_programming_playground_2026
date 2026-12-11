#include <iostream>
using namespace std;

int main() {


    int k;
    cin >> k;
  
    int a[250], b[250]; 
    int rowGroup[500], rowPos[500], colGroup[500], colPos[500];

    for (int i = 0; i < k; i++) cin >> a[i];
    for (int i = 0; i < k; i++) cin >> b[i];

    int n = 0, m = 0;
    for(int i = 0; i < k; i++){
        for(int j = 0; j < a[i]; j++){
            rowGroup[n] = i + 1;
            rowPos[n] = j;
            n++;
        }
    }
    for(int i = 0; i < k; i++){
        for(int j = 0; j < b[i]; j++){
            colGroup[m] = i + 1;
            colPos[m] = j;
            m++;
        }
    }

    cout << "TAK\n";
    for(int r = 0; r < n; r++){
        for(int c = 0; c < m; c++){
            int x = rowGroup[r], y = colGroup[c], v;
            if(x == y || (rowPos[r] + colPos[c]) % 2 != 0) v = x;  // Критерій 5: умовний оператор if else - вибір значення клітинки
            else v = y;
            cout << v << (c + 1 < m ? " " : "");
        }
        cout << "\n";
    }
    return 0;
}