#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    if(cin.fail() || n < 0 || n > 999) return 0;
    char* str = new char[n+1]; 
    for(int i = 0; i < n; i++ ){
        cin >> str[i];
    }

    //scanf("", &str);
    //printf("%s", str);

    char* strc = new char[1000];
    int count = 1;
    int max = 1;
    char maxc;
    for(int i = 0; i < strlen(str); i++){
        if(str[i] == str[i+1]){
            count+=1;
        } else{
            cout << str[i] << count;
            if(max < count){
                max = count;
                maxc = str[i];

            }
            count = 1;
        }
    }
    cout << endl;
    cout << maxc << " " << max << endl;

    return 0;
}