/*
Белаш Матвій ШІ-12
Завдання з алготестеру "Трохи складніші запити"
*/
#include <iostream>


using namespace std;

void one(long long* b, long long n){

    long long max = 0;
    cin >> max;

    int left = 0;
    int right = n - 1;
    int seredina = 0;

    while(left <= right){
        int mid = left + (right - left) / 2;
        if(b[mid] <= max){
            seredina = mid + 1; 
            left = mid + 1; 
        }else{
            right = mid - 1;
        }
    }

    std::cout << seredina << endl;

}

void sum(long long* a, long long* b, long long n){

    long long sum = 0; 
    for(int i = 0; i < n; i++){
        sum += a[i];
        b[i] = sum;
    }

}

void two(long long* b, long long n){

    long long id = 0;
    long long d = 0;
    cin >> id >> d;

    for(int i = id - 1; i < n; i++){
        b[i] += d;
    }

}



int main(){

    long long n = 0, m = 0;
    cin >> n >> m;

    long long a[n];
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    long long b[n];

    sum(a, b, n);

    for(int i = 0; i < m; i ++){
        int v = 0;
        cin >> v;
        switch(v){
            case 1: one(b, n); break; 
            case 2: two(b, n); break;
        }
    }
    return 0;

}