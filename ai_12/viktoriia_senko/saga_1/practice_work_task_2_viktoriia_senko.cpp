#include <iostream>
#include <cmath>
using namespace std;
int main(){
    double a, b, R;

    cout <<"Введіть точки центру кола(a, b) та радіус R:";
    cin >> a>> b>> R;
    if(R<=0){
        cout<<"Радіус має бути більшим за 0."<<endl;
        return 1;
    }
    //Критерій 6: використано одновимірні масиви для зручності запису значень 5 точок
    double x[5];
    double y[5];

    cout <<"Введіть координати 5 точок:";
    for(int i=0; i<5; i++){
        cin >> x[i]>>y[i];

        if(sqrt(pow((x[i]-a), 2) + pow((y[i]-b), 2))<=R){
            cout<<"Точка "<< x[i]<<" "<<y[i]<<" потрапляє в окружність."<<endl;
        }
        else  cout<<"Точка "<< x[i]<<" "<<y[i]<<" не потрапляє в окружність."<<endl;
    }
    return 0;
}