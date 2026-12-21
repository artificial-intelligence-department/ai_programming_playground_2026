#include <iostream>

using namespace std;

int main(){
    int n, m;
    cin >> n >> m;
    if(n < 0 || n > 15 || m < 0 || m > 15){
        return 0;
    }

    enum class label{
        WITHOUTGLUTEN = 1;
        WITHOUTLAK = 2;
        VEGAN = 4;
        ORGANIC = 8;
    }



    return 0;
}