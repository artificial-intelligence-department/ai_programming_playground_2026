#include <iostream>

using namespace std;

int main(){

    int a[1000];
    int n;
    int k;
    cin >> n;
    cin >> k;

    for(int i = 0;i < n;i++){
        cin >> a[i];
    }

    for(int i = 0; i < n;i++){
        for(int j = 0; j < n -i -1;j++){
            if(a[j] > a[j + 1]){
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    
    }

    int b[1000];
    b[0] = a[0];
    int c = 1;
    for(int i = 1;i < n;i++){
        if(a[i] != a[i - 1]){
            b[c] = a[i];
            c++;
        }
    }

    k = k % c;
    for(int step = 0;step < k;step++){
        int first = b[0];
        for(int i = 0;i < c - 1;i++){
            b[i] = b[i + 1];
        }
        b[c - 1] = first;
    }

    cout << c << endl;
    for(int i = 0; i < c;i++){
        cout << b[i]<< " ";
    }

return 0;
}