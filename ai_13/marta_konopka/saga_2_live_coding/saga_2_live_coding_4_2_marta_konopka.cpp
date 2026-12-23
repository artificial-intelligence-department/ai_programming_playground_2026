#include <iostream>

using namespace std;

int main(){

    int n = 0;
    int p = 0;

    if(!(cin >> n >> p) || n > 1000 || n < 1 || p < 0){
        cout << "Помилка";
    }

    long long x[1000];
    bool visited[1000];

    for(int i = 0; i < n; i++){
        if(!(cin >> x[i])){
            cout << "Помилка";
        }
        visited[i] = false;
    }

    int length = 0;

    for(int j = 0; j < n; j++){
       int shortest = -1;
        for(int i = 0; i < n; i++){
        if(!(visited[i])){
            if(abs((x[i] - p)) < abs((x[shortest] - p))){
                shortest = i;
            }
        }
    }

    visited[shortest] = true;
    length += abs(x[shortest] - p);
    p = x[shortest];

    cout << shortest + 1 << " ";
}

cout << "\n" << length;

    return 0;
}