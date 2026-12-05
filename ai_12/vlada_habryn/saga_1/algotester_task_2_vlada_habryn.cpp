#include <iostream>
using namespace std;

int main(){
    int x;
    // Критерій 17: вказівник для роботи з динамічним масивом кількості повторень чисел
    int* count = new int[50001]();
    while(cin>>x){
        count[x]++;
    }
    bool first = true;
    for (int i = 0; i<50001; i++){
        for(int j = 0; j<count[i]; j++){
            if(!first){
                cout<<" ";
            }
            cout<<i;
            first = false;
        }
    }
    delete[] count;
    cout<<endl;

    return 0;
}