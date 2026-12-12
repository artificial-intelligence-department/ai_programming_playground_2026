//непередбачувана погода Мельник Олександра ШІ-13
#include <iostream>
using namespace std;
bool isgood_day(int t){
    return t>0;
}
int main()
{
    int n;
    cin>>n;
    int f[n];
    int i=0;
    //вимога 8 - використано цикл do while (зчитуємо температури)
    do{
        cin>>f[i];
        i++;
    }
    while(i<n);
    i=0;
    //вимога 9 - використано цикл while (перебираємо всі дні)
    while(true){
        if (i==n){
            //вимога 11 - використано оператор break (коли пройшли всі дні)
            break;
        }
    int day=i+1;
    int temp=f[i];
    i++;
    if (!isgood_day(temp)){
        continue;
    }
    cout<<day<<" ";
    }
}
