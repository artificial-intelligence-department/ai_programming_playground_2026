#include <iostream>
#include <cctype>
#include <cstring>

using namespace std;

int main(){
    int n;
    scanf("%d", &n);

    char** names = new char*[n];
    char** surnames = new char*[n];
    for(int i = 0; i < n; i++){
        names[i] = new char[21];
        surnames[i] = new char[21];
        scanf("%20s %20s", names[i] , surnames[i]);
        printf("%1s.", names[i]);
    }


    return 0;
}