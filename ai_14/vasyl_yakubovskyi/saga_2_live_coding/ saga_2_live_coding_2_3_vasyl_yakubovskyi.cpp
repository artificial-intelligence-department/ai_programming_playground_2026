#include<iostream>

using namespace std;

int findCount(int *a, int l, int r, int x){
    if(l > r){
        return l;
    }
    int mid = (r+l) / 2;
    if(a[mid] >= x){
        return findCount(a, mid + 1, r, x);
    }
    return findCount(a, l, mid - 1, x);
}

int findFirst(int *a, int l, int r, int x){
    if(l > r){
        return -1;
    }
    int mid = (r+l) / 2;
    if(a[mid] == x){
        int left = findFirst(a, l, mid - 1, x);
        if(left != -1){
            return left;
        }
        return mid;
    }
    if(a[mid] > x){
        return findFirst(a, mid + 1, r, x);
    }
    return findFirst(a, l, mid - 1, x);
}

int findSum(int *a, int n){
    if(n <= 0){
        return 0;
    }
    return a[n - 1] + findSum(a, n - 1);
}

int main (){
    int n, x;
    if(!(cin >> n >> x) || n < 1 || n > 2000 || x < 1 || x > 1000){
        cout << "Error!" << endl;
        return 1;
    }

    int a[2000];
    for(int i = 0; i < n; i++){
       if(!(cin >> a[i]) || a[i] < 1 || a[i] > 1000){
            cout << "Error!" << endl;
            return 1;
         }
    }

    int count  = findCount(a, 0, n - 1 , x);
    int firstInd  = findFirst(a, 0, n - 1 , x);
    int sum = findSum(a, count);

    cout << count << endl;
    if(firstInd == -1){
        cout << 0 << endl;
    }else{
        cout << firstInd + 1 << endl;
    }
    cout << sum << endl;


    return 0;
}