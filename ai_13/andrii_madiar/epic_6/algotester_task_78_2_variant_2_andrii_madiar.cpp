#include <iostream>
#include <string>
using namespace std;
struct dynamicArr{
    int *arr;
    int size;
    int cap;

    int& operator[](int index){//для перегрузки [] він має бути всередині структури
    return arr[index];
}
};
void init(dynamicArr* d){
    d->size = 0;
    d->cap = 1;
    d->arr = new int[d->cap];
}//конструктор і деструктор
void destroy(dynamicArr* d){
    delete[] d->arr;
    d->arr = nullptr;
}
void antiOverflow(dynamicArr* d, int finalSize){//для перевірки потреби розширення кепу
    if(finalSize < d->cap)return;
    while(finalSize >= d->cap)d->cap *= 2;
        int *b = new int[d->cap];
        for(int i = 0; i<d->size; i++)b[i] = d->arr[i];
        delete[] d->arr;
        d->arr = b;
}
void incert(dynamicArr* d, int index, int N, int newArr[]){
    antiOverflow(d, d->size+N);
    for(int i = d->size-1; i>=index; i--){//зсув задом наперед щоб випадково нічого не перезаписати
        d->arr[i+N] = d->arr[i];
    }
    for(int i = 0; i<N; i++){
        d->arr[i+index] = newArr[i];
    }

    d->size += N;
}
void erase(dynamicArr* d, int index, int N){
    for(int i = index; i+N < d->size; i++){
        d->arr[i] = d->arr[i+N];
    }
    d->size -= N;
}
int arrSize(dynamicArr* d){
    return d->size;
}
int arrCap(dynamicArr* d){
    return d->cap;
}
ostream& operator<<(ostream &os, const dynamicArr &d){
    for(int i = 0; i<d.size; i++){
        if(i>0) os << " ";
        os << d.arr[i];
    }
    os <<endl;
    return os;
}
int main(){
    int Q = 0, index = 0, n = 0;
    dynamicArr dArr;
    init(&dArr);
    string choice;
    cin >> Q;
    for(int i = 0; i<Q; i++){
        cin >> choice;
        if(choice == "insert"){
            cin >> index >> n;
            int *arr = new int[n];
            for(int i = 0; i<n; i++)cin >> arr[i];
            incert(&dArr,index, n, arr);
            delete[] arr;
            cout <<endl;
        }else if(choice == "erase"){
            cin >> index >> n;
            erase(&dArr, index, n);
            cout <<endl;
        }else if(choice == "size"){
            cout << arrSize(&dArr) <<endl;
        }else if(choice == "capacity"){
            cout << arrCap(&dArr) <<endl;
        }else if(choice == "get"){
            cin >> index;
            cout << dArr[index] <<endl;
        }else if(choice == "set"){
            int newNum;
            cin >> index >> newNum;
            dArr[index] = newNum;
        }else if(choice == "print"){
            cout << dArr <<endl;
        }
    }
    destroy(&dArr);
    return 0;
}