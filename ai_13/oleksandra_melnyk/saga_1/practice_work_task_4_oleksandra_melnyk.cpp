#include <iostream>
using namespace std;
int main(){
    //вимога 4 - використана цілочисельна константа (кількість чисел яку вводить користувач)
    const int N=5;
    double x,sum=0;
    cout<<"Введіть "<<N<<" дробових чисел: "<<endl;
    for (int i=1; i<=N; i++){
        cout<<i<<" число: ";
        while(!(cin>>x))
    {
        cout<<"Помилка. Введіть число."<<endl;
        cin.clear();
        cin.ignore(10000,'\n');
    }
        sum+=x;
    }
    cout<<"Середнє: "<<sum/N<<endl;
    return 0;
}