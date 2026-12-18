#include <iostream>
using namespace std;

enum Status {gluten = 1, lactose = 2, vegan = 4, organic = 8};

int toBinary(int n) {
    int binCode[4];
    int power = 1;
    for (int i = 1; i < 5; i++) {
        binCode [4 - i] = n % (2 * power);
        power *= 2;
    }
    
}