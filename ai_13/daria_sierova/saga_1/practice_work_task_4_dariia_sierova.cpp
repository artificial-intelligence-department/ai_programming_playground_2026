#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    const float h = 0.5;

    cout << "+----------+----------+" << endl;
    cout << "|    x     |    y     |" << endl;
    cout << "+----------+----------+" << endl;

    for(float x = -2; x <= 2; x += h){
        double y = -2.4 * x + 5 * x - 3;
        cout << "|" << setw(9) << x << " | " << setw(8) << y << " | " << endl;
    }
    cout << "+----------+----------+" << endl;
    return 0;
}