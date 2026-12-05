#include <iostream>
#include <iomanip>
using namespace std;
double strum(double U,double R){ // параметри U і R функції; аргументи u і r передаються при виклику
    return U/R;
}
int main(){
    double u,r,a,b,c,d;
    cout<<"Obchyslennya syly strumu v elektrychnomu lantsyuzi"<<endl;
    cout<<"Napruga (volt) > ";cin>>u;
    cout<<"Opir (Om) > ";cin>>r;
    cout<<"Syla strumu: "<<fixed<<setprecision(3)<<strum(u,r)<<" Amper"<<endl;

    cout<<"Obchyslennya riznytsi tvoriv (a*b)-(c*d)"<<endl;
    cout<<"Vvedit a b c d: ";cin>>a>>b>>c>>d;
    cout<<"Riznytsya: "<<setprecision(10)<<a*b-c*d<<endl;
    return 0;
}