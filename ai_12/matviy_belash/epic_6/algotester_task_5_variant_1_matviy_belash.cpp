#include <iostream>
#include <cmath>

using namespace std;

struct balls {int degree; int bit;};

int main(){

    balls a[8][8];
    int z = 0;
    for(int i = 0; i < 8; i++){
        for(int j =0; j < 8; j++){
            a[i][j].degree = z++;
            a[i][j].bit = 0;
        }
    }

    unsigned long long start_value = 0;
    int numb_bit = 0;
    cin >> start_value;
    unsigned long long start_value_copy = start_value;
    if(start_value > 0){
        while(start_value_copy != 0){
            if(start_value_copy % 2 != 0){
                for(int i = 0; i < 8; i++){
                    bool stop = false;
                    for(int j = 0; j < 8; j++){
                        if(a[i][j].degree == numb_bit){
                            a[i][j].bit = 1;
                            stop = true;
                            break;
                        }
                    }
                    if(stop) break;
                }
            }
            start_value_copy /= 2;
            numb_bit++;
        }
    }
    unsigned long long our_value = 0;
    int n = 0;
    int x = 0, y = 0;
    cin >> n;

    for(int k = 0; k < n; k++){
        cin >> x >> y; 
        for(int i = 0; i < 8; i++){
            if(a[x-1][i].bit == 1) a[x-1][i].bit = 0;
            else a[x-1][i].bit = 1;
        }
        for(int i = 0; i < 8; i++){
            if(i == x - 1) continue;
            if(a[i][y-1].bit == 1) a[i][y-1].bit = 0;
            else a[i][y-1].bit = 1;
        }
    }
    for(int i = 0; i < 8; i++){
        for(int j =0; j < 8; j++){
            if(a[i][j].bit == 1){
                our_value += (1ULL << a[i][j].degree);
            }
        }
    }
    

    cout << our_value;

    return 0;
}