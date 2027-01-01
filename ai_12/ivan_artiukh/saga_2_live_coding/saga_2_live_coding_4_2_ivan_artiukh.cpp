#include <iostream>
#include <limits>
#include <cmath>
using namespace std;

int main(){
    int n = 0;
    int p = 0;
    cin >> n >> p;
    int coords[1000];
    bool visited[1000];
    for(int i = 0; i < n; i++){
        cin >> coords[i];
        visited[i] = false;
    }
    long long sum = 0;
    for(int i = 0; i < n; i++){
        int min_index = -1;
        int min_coord = __INT_MAX__;
        for(int j = 0; j < n; j++){
            if(abs(p-min_coord) > abs(p-coords[j]) && !visited[j]){
                min_index = j;
                min_coord = coords[j];
            }
        }
        sum += abs(p - min_coord);
        p = min_coord;
        cout<<min_index + 1 << " ";
        visited[min_index] = true;
    }
    cout << endl << sum << endl;
    return 0;
}