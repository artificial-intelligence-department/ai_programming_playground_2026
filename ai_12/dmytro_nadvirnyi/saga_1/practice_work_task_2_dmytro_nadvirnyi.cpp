#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double a=1.7,b=2.3,x,y,z,pidkoren;
    cout<<"x\ty\tz"<<endl;
    
    for(x=-1;;x+=0.9){ // цикл for: перебір x з кроком 0.9

        if(x>1){
            break;
        } // break виходить з циклу при x>1, continue пропускає точку, де логарифм не існує
        
        for(y=-2;y<=2;y+=1){
            if(x*y>0){ // розгалуження: вибір гілки функції за умовою xy>0
                pidkoren=a*x*x+b*y*y*y;
                if(pidkoren<=0){cout<<x<<"\t"<<y<<"\tne isnuye"<<endl;continue;}
                z=log(sqrt(pidkoren));

            } else {
                z=pow(a,x)+pow(b,y);
            }
            
            cout<<x<<"\t"<<y<<"\t"<<z<<endl;
        }
    }
    return 0;
}