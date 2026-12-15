#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int main(){
    char s[1005];
    fgets(s, 1000, stdin);
    int L= strlen(s);
    char ** stringi = new char* [1001];
    for(int i=0; i<L-1; i++){
        char * m= new char [1000];
    }

    if (s[L-1]=='\n'){s[L-1]='0';}
    int start=0;
    int i=0;
    int count=0;
    while(s[i]!='0'){
        
        while(i){
            if(s[i]=','){
                start=i;
                count++;
            }


        }
        i++;

    }




    for(int i=0; i<L-1; i++){
        delete stringi[i];
    }
    delete[] stringi;
    return 0;
}