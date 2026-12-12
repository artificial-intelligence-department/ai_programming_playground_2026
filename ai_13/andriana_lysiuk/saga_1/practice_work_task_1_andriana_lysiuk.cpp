#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double a, b, c;
    double p, s;
    double ha, hb, hc;

    cin >> a >> b >> c;
    
    p = (a + b + c) / 2.0; 
    s = sqrt(p * (p - a) * (p - b) * (p - c));

    ha = (2.0 * s) / a;
    hb = (2.0 * s) / b;
    hc = (2.0 * s) / c;

    cout << "ha = " << ha << endl;
    cout << "hb = " << hb << endl;
    cout << "hc = " << hc << endl;

    return 0;
}
