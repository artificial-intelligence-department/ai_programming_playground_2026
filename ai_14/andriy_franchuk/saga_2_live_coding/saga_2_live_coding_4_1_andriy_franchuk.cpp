#include<iostream>

using namespace std;

int main(){
    int N;
    int w;
    cin >> hex >> N;
    cin >> dec >> w;
    if(w > 1000 || w < 1){
        return 0;
    }
    int d1 = N/(16*16*16*16);
    int d2 = N%(16*16*16*16);

    cout << d1 << " " << d2 << endl;
    cout << abs(d1-d2)/1000 << endl;
    int l = 0;
    switch (abs(d1-d2)/1000)
    {
    case 0:
        l = 3000;
        break;
    case 1:
        l = 5000;
        break;
    case 2:
        l = 8000;
        break;
    case 3:
        l = 8000;
        break;
    default:
        l = 12000;
        break;
    }
    int S;
    S = l+w*200;
    if(d1/1000 != d2/1000){
        S += 1500;
    }
    cout << S;
}