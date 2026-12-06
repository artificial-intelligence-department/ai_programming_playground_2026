//Заснув на клавіатурі №2833
#include <iostream>
using namespace std;

int main() {
    int n;
    char a[100000];//№6 одновимірний масив
    cin>>n;
    for(int i=0;i<n;i++){//№10 цикл  for
        cin>>a[i];
    }
    int i = 1;
    int count = 1;
    int best = 1;
    while (i < n) {//№9 цикл while
       if (a[i] == a[i-1]) {
          count++;
          if (count > best) {
            best = count;
            }
          i++;
           continue;//№11 оператор continue
        }
        count=1;
        i++;
    }
    cout<<best;
    return 0;
}