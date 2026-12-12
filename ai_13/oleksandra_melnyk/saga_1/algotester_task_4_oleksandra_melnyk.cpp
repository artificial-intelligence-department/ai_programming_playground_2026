//НСК Мельник Олександра ШІ-13
#include <iostream>
using namespace std;
//вимога 16 - використано свою структуру (зберігає 3 числа з умови)
struct Numbers{
    long long a,b,c;
};
//вимога 12 - використано рекурсивну функцію (пошук НСД за алгоритмом Евкліда)
long long gcf(long long x, long long y){
    if (y==0){
        return x;
    }
    return gcf(y,x%y);
}
long long lcm(long long x, long long y){
    return (x/gcf(x,y))*y;
}
int main()
{
    Numbers num;
    cin>>num.a>>num.b>>num.c;
    long long w=lcm(num.a, lcm(num.b,num.c));
    cout<<w;
    
}
