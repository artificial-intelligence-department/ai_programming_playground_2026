#include <iostream>

using namespace std;

struct Battery {
    int x;
    bool lifted = false;
};

int main(){
    int n, p;
    cin >> n;
    Battery *bat = new Battery[n];
    for(int i=0;i<n;i++){
        cin >> bat[i].x;
    }
    cin >> p;

    bool *up = new bool[100003]();   
    up[p] = true;                    
    int count = 0;

    for(int i=0;i<n;i++){
        int a = bat[i].x;
        int b = bat[i].x + 1;

        if(up[a] || up[b]){          
            bat[i].lifted = true;
            up[a] = true;            
            up[b] = true;
            count++;
        }
    }

    cout << count << endl;
    delete[] bat;
    delete[] up;
    return 0;
}