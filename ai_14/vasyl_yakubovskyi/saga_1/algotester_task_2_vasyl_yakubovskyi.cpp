//Ігор та дартс

#include <iostream>
#include <cmath>

using namespace std;

const int MAXVAL = 100;

int main (){
    int n = 0;
    cin >> n;

    int m[MAXVAL][MAXVAL];
    int iteration = round(static_cast<double>(n)/2 -1);
    
    for(int j = 0; j <= iteration; j++){

        for(int i = j; i < n - j; i++){
                m[j][i] = j+1; //перший рядок
            }
        for(int i = j; i < n - j; i++){
            m[n-j-1][i] = j+1; //останній рядок
        }
        for(int i = j; i < n - j; i++){
            m[i][j] = j+1;
        }
        for(int i = j; i < n - j; i++){
            m[i][n-j-1] = j+1;
        }
    }

    char val;
    long long res = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> val;
            if(val == 'X'){
                res += m[i][j];
            }
        }
    }


    cout << res << endl;
    


    return 0;
}