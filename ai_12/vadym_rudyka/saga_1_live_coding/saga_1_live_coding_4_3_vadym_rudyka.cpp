#include <cstdio>

using namespace std;

struct Store {
    char name[21];
    int *prices;
    int sum;
};

int priceSum(Store store, int p){
    int sum = 0;
    for (int i = 0; i<p; i++){
        sum += *(store.prices + i);
    }
    return sum;
}

int main(){
    int s, p;

    scanf("%d %d", &s, &p);
    Store *stores = new Store[s];

    for (int i = 0; i<s; i++){
        scanf("%20s, ", stores[i].name);
        stores[i].prices = new int[p];
        for (int j = 0; j<p; j++){
            scanf("%d", &stores[i].prices[j]);
        }
    }

    for (int i = 0; i<s-1; i++){
        for (int j = i+1; j<s; j++){ //тут це теж працює, але краще було bubble sort
            if (priceSum(stores[i], p) > priceSum(stores[j], p)){
                Store temp = stores[i];
                stores[i] = stores[j];
                stores[j] = temp;
            }
        }
    }

    for (int i = 0; i<s; i++){
        printf("%.20s %d\n", stores[i].name, priceSum(stores[i], p));
    }
    int summary = priceSum(stores[s-1], p) - priceSum(stores[0], p);
    printf("%d", summary);

    return 0;
}