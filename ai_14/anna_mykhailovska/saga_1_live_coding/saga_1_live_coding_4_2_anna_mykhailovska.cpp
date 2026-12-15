#include <iostream>
using namespace std;

int main(){
    int n, b;
    cin >> n;
    cin >> b;

    int p [2000];

    for (int i = 0; i < n; i ++){
        cin >> p[i];
    }

    int bestsum = 0;
    int best = 0;
    for (int i = 0; i < n; i ++){
        for (int j = 1; j < n; i ++ ){
            if ((p[i] + p [j]) > bestsum){
                bestsum = p[i] + p [j];
            }
            if (bestsum > best){
                best = bestsum;
            }
            
        }  
    }

    cout << best;

}