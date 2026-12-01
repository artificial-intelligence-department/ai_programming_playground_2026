//селф практіс task 1, гори акамуляторів
#include <iostream>
using namespace std;
const int MAX = 200000;
struct Acumulator{
    int pos;
    bool lifts;
};
Acumulator acum[MAX];
int main(){
    int n = 0;
    cin >> n;
    for(int i = 0; i<n; i++){
        cin >> acum[i].pos;
        acum[i].lifts = false;
    }
    int ps = 0;
    cin >> ps;
    acum[ps].lifts = true;
    int count = 0;
    for(int i = 0; i<n; i++){
        int x = acum[i].pos;
        if(acum[x].lifts || acum[x+1].lifts){
            count++;//якщо хочаб один потрапить то піднятий теж
            acum[x].lifts = true;
            acum[x+1].lifts = true;
        }
    }
    cout << count;
    return 0;
}