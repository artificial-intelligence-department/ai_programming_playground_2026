#include <iostream>

using namespace std;

int bit_sum(int x, int base){

    if(x == 0){
        return 0;
    }
    int sum = 0;
    while(x != 0){
        sum += x % base;
        x /= base;
    }
    return sum;

}

int main(){

    int w = 0, p = 0;

    cin >> w;
    if(cin.fail() || w < 1 || w > 65535) return 0; // у всіх кодах (окрім 3) можна було б виконати валідацю через масив char
    cin >> p;                                      // створювати char buff[200] і вводити через cin.getline(buff, 200) 
    if(cin.fail() || p < 1 || p > 65535) return 0; // ця валідація була б найбезпечнішою, однак я не впевнений чи вона дозволяється
                                                   // бо зробити щоб програма могла читати одразу кілька введень водночас можна але це може зайняти трохи часу
    unsigned int cost = (p * w) / 1000;

    printf("%04X %04X %06X\n", w, p, cost);
    int sum = bit_sum(w, 16) + bit_sum(p, 16) + bit_sum(cost, 16);
    sum %= 16;
    printf("%X\n", sum);
    
    int level = 0;
    if(w <= 19999) level = 1;
    else if(w > 19999 && w <= 39999) level = 2;
    else level = 3;

    switch(level){

        case 1:{
            cout << "BAG\n";
            break;
        }

        case 2:{
            cout << "BOX\n";
            break;
        }
        
        case 3:{
            cout << "CRATE\n";
            break;
        }
    }




    return 0;
}