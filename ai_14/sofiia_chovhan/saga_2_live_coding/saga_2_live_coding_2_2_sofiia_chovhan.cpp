#include <iostream>
using namespace std;

int main(){
int n, L;
if(!(cin >> n >> L) || n < 1 || n > 2000 || L < 1 || L > 1000000){
    return 1;

}
int t[2000];
for( int i = 0; i < n; i++){
if(!(cin >> t[i]) || t[i] < 1
 || t[i] > 10000){
    return 1;
 }
}

int Maxcount = 0;
int start = 0;
int Maxsum = 0;

for (int k = 0; k < n; k++){
    int count = 0;
    int sum = 0;
    for( int j = k; j < n; j++){
        sum += t[j];
        if(sum > L){
            break;
        }
        count ++;
        if(count > Maxcount){
            Maxcount = count;
            start = k + 1;
            Maxsum = sum;

        }
    }

}
cout << Maxcount << " " << start << "\n" << Maxsum << endl;
    return 0;
}