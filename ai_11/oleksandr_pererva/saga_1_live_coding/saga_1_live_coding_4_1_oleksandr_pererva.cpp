#include <iostream>

using namespace std;

int main(){
    int n;
    int b;
    if(!(cin >> n) || n < 0 || n > 1000000000){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    if(!(cin >> b) || b < 2 || b > 16){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    char a[10];
    int count = 0;
    if(n == 0){
        cout <<"0"<<endl<<++count<<endl<<"YES";
        return 0;
    }
    while(n > 1){
        if(n % b >= 0 && n % b <= 9){
            a[count++] = n % b + '0';
        }
        else{
            a[count++] = n % b - 10 + 'A';
        }
        n /= b;
    }
    if(n > 0 && n<= 9){
        a[count++] = n + '0';
    }
    for(int i = count-1; i >= 0; i--){
        cout<< a[i];
    }
    bool c = true;
    for(int i = 0; i < count; i++){
        if(a[i] != a[count - 1]){
            c = false;
            break;
        }
    }
    cout<<endl;
    cout<<count<<endl;
    if(c) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
}   