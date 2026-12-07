#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main(){

    const int N_A = 3; //Критерій 4: використано цілочисельну константу 
    const int N_X = 6;

    double ha = 0.5, hx = 0.2, b = 1.2; 
    double y[N_A][N_X]; // Критерій 7: двовимірний масив - зберігає таблицю значень y[a][x]

    
    for(int i = 0; i < N_A; i++){  // Критерій 10: цикл for - перебір a від 1 до 2 із кроком ha та x від 0 до 1 із кроком hx
        double a = 1 + i * ha;
        for(int j = 0; j < N_X; j++){
            double x = j * hx;
            if(fabs(a - 0.5) < 1e-9){ 
                y[i][j] = 0;
            }else{
                y[i][j] = (4 * a * x * x + 37 * x + b) / (a - 0.5);
            }
        }
    }

   
    cout << fixed << setprecision(2) << "  a \\ x |"; 
    for(int j = 0; j < N_X; j++){
        cout << setw(8) << j * hx;
    }
    cout << endl;
    for(int i = 0; i < N_A; i++){
        cout << setw(7) << 1 + i * ha << " |";
        for(int j = 0; j < N_X; j++){
            cout << setw(8) << y[i][j];
        }
        cout << endl;
    }
    return 0;
}