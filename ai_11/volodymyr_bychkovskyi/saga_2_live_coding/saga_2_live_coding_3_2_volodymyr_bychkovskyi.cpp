#include <iostream>
using namespace std;


int main(){
    int n=0;
    int X=0;
    cout << "Введіть кількість ящиків: ";
    if(!(cin>>n)||n<1||n>2000) return 0;
    cout << "Введіть вагу: ";
    if(!(cin>>X)||X<1||X>1000) return 0;
    int * arr = new int[n];
    cout << "Введіть ваги ящиків, у спаданні: ";
    for(int i=0; i<n; i++){
         if(!(cin>>arr[i])||arr[i]<1||arr[i]>1000) return 0;
    }
    int sum = 0;
    int first = 0;
    bool is = true;
    int count = 0;
    for(int i =0; i<n; i++){
        if (arr[i]>=X){
            sum +=arr[i];
            count++;
            if(arr[i]==X && is){
                first = i+1;
                is=false;
            }
        }
    }
    
    cout << count << endl;
    cout << first << endl;
    cout << sum << endl;
    delete[] arr;
}