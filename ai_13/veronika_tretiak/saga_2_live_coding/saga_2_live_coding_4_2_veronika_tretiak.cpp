#include <iostream>

using namespace std;

int main(){
    int count = 0;
    int adds, dot;
    cout << "Введіть кількість адрес та початкову точку: ";
    cin >> adds >> dot;
    if(cin.fail() || adds < 1 || adds > 1000){
        cout << "Помилка введення";
        return 1;
    }
    int n[1000];
    bool visited[1000] = {};
    for(int i = 0; i < adds; i++){
        cin >> n[i];
    }
    for(int j = 0; j < adds; j++){
        int b = -1;
        long long minimumd = 10000;
        int curr = dot;
        for(int k = 0; k < adds; k++){
            if(!visited[k]){
                int d = abs(n[k] - curr);
            if(d < minimumd){
                minimumd = d;
                b = k;
             }
            }
        }
        visited[b] = true;
        count += minimumd;
        curr = n[b];
        cout << b + 1 << " ";

    }
    cout << endl << count;
        return 0;
    }