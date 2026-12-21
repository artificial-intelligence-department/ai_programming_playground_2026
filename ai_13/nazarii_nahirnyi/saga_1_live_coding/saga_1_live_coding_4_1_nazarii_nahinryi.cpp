#include <iostream>
#include <cmath>
using namespace std;

long long powww(int a, int countt){
for(int i = 0; i <countt; i++){
if(countt == 0) return 1;
a *= a;
}
return a;
}

int main(){
int n;
cin >> n;
int s;
cin >> s;
long long ans = 0;
int count = 0;
while(n>0){
ans += (n%s)*pow(10,count);
n /=s;
count++;
}
bool good = 1;
int j = count-1;
for(int i =1; i<count/2; i++){
if(ans%10*i != ans/(10*j)) good = 0;
j--;
}
if(s>10) cout << hex << ans << endl;
else cout << ans << endl;
cout << count << endl;
if(good) cout << "YES" << endl;
else cout << "NO" << endl;
return 0;
}