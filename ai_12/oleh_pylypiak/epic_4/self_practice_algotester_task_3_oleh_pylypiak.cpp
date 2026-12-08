//1851
//Цікавий масив
#include <iostream>
using namespace std;

int main (){
    int n;
    cin >> n;
    int a[n];
    int sumasprava=0;
    int sumazliva=0;
    for (int i=0; i<n; i++){
        cin >> a[i];
    }
    for (int i=0; i<n; i++){
        sumasprava+=a[i];
    }
    for(int k=0; k<n-1; k++){
        sumazliva+=a[k];
        sumasprava-=a[k];
        if(sumazliva == sumasprava){
            cout << "TAK" << endl;
            return 0;
        }
    }
    cout << "NI" << endl;
    return 0;
}