#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

struct Prescription{
    char name[25];
    int count;
};

struct Deque{
    Prescription mas[2100];
    int start = 1050;
    int end = 1050;
};

struct Pharmacy{
    Deque q;
    int num;
};

int main(){
    int n;
    if(!scanf("%d", &n)){return 1;}

    for(int i = 0; i < n; i++){
        char cmd[30];
        scanf("%s", &cmd);
        if(strcmp(cmd, "ADD") == 0){

        }
        else if(strcmp(cmd, "URGENT") == 0){

        }
        else if(strcmp(cmd, "GIVE") == 0){
            
        }
        else if(strcmp(cmd, "STAT") == 0){
            
        }
        else if(strcmp(cmd, "PRINT") == 0){
            
        }
    }

    return 0;
}