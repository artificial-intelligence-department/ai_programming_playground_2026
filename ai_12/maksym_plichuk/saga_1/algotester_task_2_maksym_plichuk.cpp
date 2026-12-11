#include <iostream>
#include <iomanip>
using namespace std;

int main (){
    int n;
    cin >> n;
    int bills = 0;

    while (n > 0)
    {
        if (n >= 500){
            n -= 500;
            bills++;
        }
        else if (n >= 200){
            n -= 200;
            bills++;
        }
        else if (n >= 100){
            n -= 100;
            bills++;
        }
        else if (n >= 50){
            n -= 50;
            bills++;
        }
        else if (n >= 20){
            n -= 20;
            bills++;
        }
        else if (n >= 10){
            n -= 10;
            bills++;
        }
        else if (n >= 5){
            n -= 5;
            bills++;
        }
        else if (n >= 2){
            n -= 2;
            bills++;
        }
        else if (n >= 1){
            n -= 1;
            bills++;
        }
    }
    cout << bills << endl;
    return 0;
}