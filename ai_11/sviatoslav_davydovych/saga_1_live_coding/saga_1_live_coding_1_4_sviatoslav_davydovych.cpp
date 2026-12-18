#include <iostream>
#include <cstdio>

using namespace std;

struct Item{
    int cost;
    int pos;
    Item* next;

    Item(int c, int p, Item* n = nullptr){
        cost = c;
        pos = p;
        next = n;
    }
};

struct Receipt{
    Item* head = nullptr;
    Item* last = nullptr;
    int len = 0;
    
    void push(int val){
        if (head==nullptr){
            Item* newNode = Item(val, len);
            len++;
            head = newNode;
            last = newNode;
        }

        
    }
    
};

int main(){


    return 0;
}