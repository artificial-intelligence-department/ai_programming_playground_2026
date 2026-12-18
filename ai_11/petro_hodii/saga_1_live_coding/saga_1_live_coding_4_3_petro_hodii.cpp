#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

struct Store{
    string name;
    int *mas;
};

int calcSum(int *mas, int len){
    int sum = 0;
    for(int i = 0; i < len; i++){
        sum+= *(mas + i);
    }
    return sum;
}

int main(){
    int s,p;
    scanf("%d %d", &s, &p);

    Store* *shops = new Store*[s];
    for(int i = 0; i < s; i++){
        shops[i] = new Store;

        cin >> shops[i]->name;

        shops[i]->mas = new int[p];

        for(int j = 0; j < p; j++){
            cin >> *(shops[i]->mas + j);
        }
    }

    int min = calcSum(shops[0]->mas, p);
    int index = 0;
    for(int i = 0; i < s; i++){
        int sum = calcSum(shops[i]->mas, p);
        if(sum < min){
            min = sum;
            index = i;
        }
    }



    return 0;
}