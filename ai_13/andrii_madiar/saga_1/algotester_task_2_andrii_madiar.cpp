#include <iostream>
using namespace std;
//критерій 4 щоб задати розмір масиву
const int MAX = 123456;
//критерій 16 власна структура для збереження і довжини і позиції
struct Office{
    int length;
    int num;
};
//критерій 6 одновимірний масив
Office o[MAX];
Office temp[MAX];
void mergeSort(int l, int r){
    if(l >= r)return;
    int middle = l+(r-l) / 2;
    mergeSort(l, middle);
    mergeSort(middle+1, r);
    int i = l, j = middle+1, k = l;
    while(i <= middle && j <= r){
        if(o[i].length <= o[j].length){
            temp[k++] = o[i++];
        }else temp[k++] = o[j++];
    }
    while(i <= middle)temp[k++] = o[i++];
    while(j <= r)temp[k++] = o[j++];
    for(int m = l; m<=r; m++){
        o[m] = temp[m];
    }
}
int main(){
    int n;
    cin >> n;
    for(int i = 0; i<n; i++){
        cin >> o[i].length;
        o[i].num = i;
    }
    mergeSort(0, n-1);
    for(int i = 0; i<n; i++){
        cout << o[i].num + 1 << " ";
    }
    return 0;
}