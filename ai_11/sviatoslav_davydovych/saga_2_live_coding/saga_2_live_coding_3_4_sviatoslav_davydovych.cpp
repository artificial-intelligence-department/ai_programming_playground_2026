#include <stdio.h>
#include <string.h>

using namespace std;

struct Queue{
    char* names[100];
    int size = 0;
    int max = 0;
};

struct Stall{
    Queue q;
    int cntServed = 0;
    int cntDecline = 0;

    bool push(char* name){
        if (q.size>=q.max) {
            cntDecline++;
            return false;
        }
        q.names[q.size] = name;
        q.size++;
        return true;
    }

    bool pop(){
        if (q.size==0) return false;
        cntServed++;
        for (int i = 0; i<q.size-1; i++){
            q.names[i] = q.names[i+1];
        }
        q.size--;
        return true;
    }
};

int main(){
    int K, n;
    if (scanf("%d %d", &K, &n)!=2 || K<1 || K>100 || n<1 || n>1000){
        printf("incorrect input\n");
        return 0;
    }

    Stall myStall;
    myStall.q.max = K;

    for (int i = 0; i<n; i++){
        char action[20];
        if (scanf("%19s", action)!=1){
            printf("incorrect input\n");
            return 0;
        }
        if (strcmp(action, "ARRIVE")==0){
            char* name = new char[100];
            if(scanf("%101s", name)!=1){
                printf("incorrect input\n");
                delete[] name;
                return 0;
            }
            if(!myStall.push(name)){
                printf("FULL\n");
                delete[] name;
            };
        }
        if (strcmp(action, "SERVE")==0){
            if (!myStall.pop()){
                printf("EMPTY\n");
            }
        }
        if (strcmp(action, "PRINT")==0){
            if (myStall.q.size == 0){
                printf("EMPTY\n");
            }
            else{
                for (int i = 0; i<myStall.q.size; i++){
                    printf("%s ", myStall.q.names[i]);
                }
                printf("\n");
            }
        }
        if (strcmp(action, "STAT")==0){
            printf("%d %d\n", myStall.cntServed, myStall.cntDecline);
        }
        if (strcmp(action, "SIZE")==0){
            printf("%d\n", myStall.q.size);
        }
    }

    return 0;
}