#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;

struct item{
    char name[21];
    double price = 0;
    int qty = 0;
};

struct receipt{
    item items[1000];
    int size = 0;
};

bool push(receipt &a){

}

bool pop(receipt &a){
    a.size = 0;
}

void print(receipt &a){
    long double total = 0;
    for(int i = 0; i < a.size; i++){
        total += a.items[i].price * a.items[i].qty;
        printf("%s %d %.2lf\n", a.items[i].name, a.items[i].qty, a.items[i].price);
    }
    double toPay = total;
    if(total > 100000.0l){
        toPay *= 0.95l;
    }
    printf("TOTAL: %.2lf\nPAY: %.2lf\n", total/100, toPay/100);
}

int main(){
    int n = 0;
    cin >> n;
    if(cin.fail() || n < 1 || n > 1000){
        cout << "incorrect input\n";
        return 0;
    }
   receipt a;
    for(int i = 0; i < n; i++){
        char query[20];
        scanf("%s", query);
        if(strcmp(query, "ADD") == 0){
            int n = a.size;
        scanf(" %20s", a.items[n].name);
    
        cin >> a.items[n].price >> a.items[n].qty;
        a.size ++;
        } 
        else if(strcmp(query, "PRINT") == 0){
            print(a);
        }
        else if(strcmp(query, "UNDO") == 0){
            pop(a);
        }

    }

}