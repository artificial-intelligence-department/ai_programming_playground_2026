#include <iostream>
using namespace std;
int main(){
    int n = 0;
    cin >> n;
    int arr[200006];
    int x = 0;
    int i = 1;
    while(i <= n){
        cin >> x;
        arr[i] = arr[x];
        arr[x] = i;
        i++;
    }
    arr[n + 1] = 0;
    int num = arr[0];
    while(num != 0){
        cout << num;
        num = arr[num];
        cout << " ";
    }
    return 0;
}
