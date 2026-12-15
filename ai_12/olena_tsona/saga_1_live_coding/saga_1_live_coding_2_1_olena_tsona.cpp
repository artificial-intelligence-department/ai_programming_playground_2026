#include <iostream>
using namespace std;

int main() {
    int c;
    if ( !(cin >> c) || c < 0 || c > 65535 ) {
        cin.clear();
        cin.ignore(1000, '\n');
    }

    printf("%04.X\n", c);
          // без ведучих нулів


    int al[10];
    int ah[10];
    int ahh = 0;
    int all = 0;


    while (c != 0){
        c = c / 2;


        for (int i = 15; i > 7; i--) {       //не зробила за вимогою виділіть операціями >> та &,
            al[15 - i] = c % 2; 
            int cp = al[15 - i];
        
            all = all * 10 + cp;

        }
        for (int i = 7; i > 0; i--) {
            ah[7 - i] = c % 2; 
            int cq = ah[7 - i];
            ahh = ahh * 10 + cq;

        }
    }


    int kontrol = (ahh ^ all);        
    printf("%02d", kontrol);
    
    return 0;

}