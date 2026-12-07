#include <iostream>
#include <cmath>

using namespace std;

int main(){
    int r,h;
    if(!(cin>>r>>h) || r<1 || r>100 || h<2*r || h>1000){
        cout<<"Помилка вводу"<<endl;
        return 1;
    }
    // Критерій 2 - викортстано дійсну змінну float для обчислення з невеликою точністю
    float v =(float) M_PI * r * r * h - (float)2/3 * M_PI * r * r * r;
    float s = 2 * M_PI * r * h;
    cout<<v<<" "<<s<<endl;
}