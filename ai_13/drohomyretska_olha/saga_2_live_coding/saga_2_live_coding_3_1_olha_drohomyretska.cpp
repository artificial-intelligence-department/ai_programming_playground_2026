#include <iostream>
#include <cstdio>
using namespace std;
int main () {
    unsigned int w;
    unsigned int p;
    cin >> w >> p;
    if (w < 1 || w > 65535 || p < 1 || p > 65535) {
        cout << "Помилка" << endl;
        return 0;
    }
    printf("%04X", w);
    cout << " ";
    printf("%04X", p);
    cout << " ";
    
    unsigned long long b = w * p;
    unsigned int c = b / 1000;
    printf("%06X\n", c);
    
    /*int sum = 0;
    for (int i = 0; i < w; i++) {
        sum += 
    }*/
    
     switch ((w > 0 && w < 20000) + (w > 19999 && w < 40000) + (w > 39999)) {
        case 1:
        cout << "BAG" << endl;
        break;
    
        case 2:
        cout << "BOX" << endl;
        break;

        case 3:
        cout << "CREATE" << endl;
        break; 
    
       /*if (w < 20000) {
            cout << "BAG" << endl;
        }
    
        if (w > 19999 && w < 40000) {
        cout << "BOX" << endl; }
    
        if (w > 39999) {
            cout << "CREATE" << endl;
        }*/
    
    }
    return 0;
}