#include <iostream>
using namespace std;

int sum(int n){//критерій №13 параметри та аргументи функції для використання функції для наших значень
     if(n==0){
        return 0;
     }
    int count=n*2;
    return count + sum(n-1);//критерій №12 рекурсія для підрахунку суми 
}

int main() {
    int n;
    cin>>n;
    cout<<sum(n);
    return 0;
}