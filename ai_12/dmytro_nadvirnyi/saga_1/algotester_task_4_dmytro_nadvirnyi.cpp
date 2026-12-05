#include <iostream>
using namespace std;
struct gun{int id;long long d,t;}; // власна структура даних: гвинтівка з номером, шкодою і перезарядкою
long long total(gun*g,long long x){
    return (x/g->t+1)*g->d;
}
int main(){
    gun a[3];
    long long x;
    for(int i=0;i<3;i++){
        a[i].id=i+1;
        cin>>a[i].d>>a[i].t;
    }
    cin>>x;
    gun*best=&a[0]; // вказівник на найкращу гвинтівку
    for(int i=1;i<3;i++){
        if(total(&a[i],x)>total(best,x)){best=&a[i];}
    }
    cout<<best->id;
    return 0;
}
