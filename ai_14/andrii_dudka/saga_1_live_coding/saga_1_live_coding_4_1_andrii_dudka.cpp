#include <iostream>

using namespace std;

int main(){
    long long n;
    int b;
    cin >> n >> b;
    if(b < 2 || b > 16) return 0;
    char buff[100];
    int len = 0;
    if(n == 0){
        buff[0] = '0';
        len = 1;
        cout << buff[0] << "\n" << 0 << "\nYES";
    } else{
        long long temp = n;
        while(temp > 0){
            int rem = temp % b;
            if(rem < 10){
                buff[len] = '0' + rem;
            }else{
                buff[len] = 'A' + (rem - 10);
            }
            temp /= b;
            len++;
        }
        for(int i = len - 1; i >=0; i--){
                cout << buff[i];
            }
            cout << "\n";
            cout << len << "\n";
            bool palidrome = true;
            for(int i = 0; i < len /2;i++){
                if (buff[i] != buff[len - 1 - i]){
                    palidrome = false;
                    break;
                }
            }
            if(palidrome) cout << "YES";
            else cout << "NO";
    }


}