//Зуби
#include <iostream>

using namespace std;

int main(){
    int n,k;
    cin >> n >> k;
    //в коді використаний одновимірний масив(для зберігання рядка даних)
    int a[n];
    //в коді використаний for цикл(для введення масиву)
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    int max = 0;
    int i = 0;
    //в коді використаний do while цикл(для проходження по масиву)
    do{
        int mx = 0;
        //в коді використаний while цикл(для обрахунку максимального)
        while(a[i] >= k){
            mx++;
            i++;
        }
        if(mx > max){
            max = mx;
        }
        i++;
    } while (i < n);
    cout << max;

}