#include <iostream>
using namespace std;
int main(){
    int n = 0;
    if(!(cin >> n) || n < 0 || n > 65535){
        return 0;
    }
    printf("%0.4X", n);
    //далі виділяємо старші байти
    return 0;
}