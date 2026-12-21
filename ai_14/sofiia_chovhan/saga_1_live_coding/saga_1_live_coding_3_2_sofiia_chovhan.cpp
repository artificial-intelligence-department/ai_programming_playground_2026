#include <iostream>

using namespace std;

int main(){
int n;
int a[10000];
int sum = 0;
while(!(cin >> n) || n < 0 || n > 100){
    cin.clear();
    cin.ignore(1000, '\n');
    cin >> n;
}
for(int j = 0; j < n -1; j ++){
cin >> a[j];
}
for( int j = 0; j < n -1; j++){
a[j] + a[j +1];
}

return 0;
}
