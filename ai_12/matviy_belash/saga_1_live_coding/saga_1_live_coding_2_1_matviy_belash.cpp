#include  <iostream>
#include <cstring>

using namespace std;

bool enter_code(int &x){

    char buff[200]; 
    cin.getline(buff, 200);
    for(int i = 0; buff[i] != '\0'; i ++){
        if(!isdigit(buff[i])) return false;
        x = x * 10 + buff[i] - '0';
    }
    if(x > 65535 || x < 0) return false;
    return true;

}

void translate(int x, int base){

    char bit[5];
    if(x == 0){
        bit[0] = '0';
        bit[1] = '\0';
        printf("%s\n", bit);
        return;
    }

    char system[] = "0123456789ABCDEF";
    int id = 0;
    while(x != 0){
        bit[id++] = system[x % base];
        x /= base;
    }
    bit[id] = '\0';

    for(int i = id - 1; i >= 0; i  --){
        printf("%c", bit[i]);
    }
    cout << endl;

}

int pr(int x, int base){

    if(x == 0){
        return 0;
    }
    char bit[32];
    char system[] = "0123456789ABCDEF";
    int id = 0;
    while(x != 0){
        bit[id++] = system[x % base];
        x /= base; 
    }
    bit[id] = '\0';
    int count = 0;
    for(int i = id-1; i>=0; i --){
        if(bit[i] == '1') count ++;
    }
    return count;

}

int main(){

    int code = 0;
    if(!enter_code(code)) return 0;

    translate(code, 16);

    int count = pr(code, 2);
    if(count % 2 == 0){
        cout << "EVEN\n";
    }else cout << "ODD\n";




    return 0;
}