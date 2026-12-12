#include <iostream>
#include <cmath>
using namespace std;
//вимога 2 - використання дійсних змінних (вхідні дані задачі)
const float a=0.5;
const float b=2.9;
const float x=0.3;
//вимога 3 - використана дійсна з подвійною точністю змінна (математична константа потрібна з високою точністю)
const double e=exp(1.0);
//вимога 13 - функція з параметрами (обчислення значення U)
double SUM(float a, float b, float x, double e){
    double action_1=pow(a,3)+cos(b*x)/pow(e,x);
    double action_2=b*x-sin(b*x)/pow(e,x)+1.0;
    double result=action_1/action_2;
    return result;
}
double F(float a, float b, float x, double e){
    double step_1=pow(e,2.0*x)*log(a+x);
    double step_2=pow(b,3.0*x)*log(fabs(x-b));
    double s3=step_1-step_2;
    return s3;
}
int main(){
    cout<<"U= "<<SUM(a,b,x,e)<<endl;
    cout<<"F= "<<F(a,b,x,e)<<endl;
    return 0;
}