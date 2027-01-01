
#include <iostream>

using namespace std;

int binFind(int *p, int left, int right, int target){
    int current = (left+right )/ 2;

    if (p[current] ==  target){
        while (current >= 0 && p[current-1] == p[current]){
            current--;
        }
        return current;
    }
    if (target > p[current]) binFind(p, left, right / 2, target);
    if (target < p[current]) binFind(p, left / 2, right , target);
}


int main(){
    int n, t;
    while (!(cin >> n) || n < 1 || n > 2000){
        cout << "Введіть число >= 1 та <= 2000\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    while (!(cin >>t) || t < 1 || t > 1000){
        cout << "Введіть число >= 1 та <= 1000\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int * p = new int[n+1];
    for (int i = 0; i < n; i ++ ){
        while (!(cin >>p[i]) || p[i] < 1 || p[i] > 1000){
            cout << "Введіть число >= 1 та <= 1000\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }   
    }

    bool flag = false;
    int ind = -1;
    for( int i = 0; i < n; i++){
        if (t == p[i]) {
            flag = true;
        }
        if (t < p[i]){
            ind = i;
        }
    }


    int sum1 = 0;
    if(!flag){
        cout << (ind == -1 ? 0: ind + 1) << endl << 0 << endl;

        for( int i = 0; i <= ind; i++){
            sum1 += p[i];
        } 
        cout << sum1;
        return 0;
    }


    int right_T =  binFind(p, 0, n-1, t)+1;
    int left_T = right_T;
    while (p[left_T] == p[right_T]){
        left_T++;
    }
    
    for(int i = 0; i < left_T; i++){
        sum1+= p[i];
    }
    cout << left_T << endl << right_T << endl << sum1;
    
    delete[] p;
    return 0;
}