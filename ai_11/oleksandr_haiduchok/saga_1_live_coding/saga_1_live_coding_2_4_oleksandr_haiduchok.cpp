#include <iostream>
#include <string.h>
using namespace std;
struct Customer{
    char name[1000];
    int n = 0;
};
struct Enqueue{
    Customer *tail = nullptr;
    Customer *head = nullptr;
};

int main(){
    int n = 0;
    if(!(cin >> n) || n < 1 || n > 1000){
        return 0;
    }
    cin.clear(10000);
    
    return 0;
}