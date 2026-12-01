//Задача №1123 "Стрибаючі камінці"
#include <iostream>
using namespace std;
const int TabSize= 1000001;

struct MapNode{
    long long value;
    long long key;
    bool used;

};
struct HashTable{
    int cap;
    MapNode *table;
    HashTable(int size){
        cap=size;
        table = new MapNode[cap];
        for(int i=0; i<cap; i++){
            table[i].used = false;
        }
    }    
    ~HashTable(){
        delete [] table;
    }
    int hash(long long k){
        int res = (int)(k % cap);
        return res;
    }
    long long get(long long k, long long defValue) {
        int idx = hash(k);
        while(table[idx].used){
            if(table[idx].key == k){
                return table[idx].value;
            }
            idx++;
            if (idx == cap) idx = 0;
            }
        return defValue;
    }
    void set(long long k, long long val){
        int idx=hash(k);
        while(table[idx].used){
            if(table[idx].key == k){
                table[idx].value = val;
                return;
            }
            idx++;
            if(idx == cap){
                idx=0;
            }
        }
        table[idx].key = k;
        table[idx].value = val;
        table[idx].used = true;
    }
};

int main(){
    int n;
    cin >> n;
    HashTable lastPos(TabSize);
    HashTable occupied(TabSize);
    for(int i=0; i<n; ++i){
        long long a;
        cin>>a;
        long long pos = lastPos.get(a, 0);
        while (occupied.get(pos, 0) == 1) {
            pos += a;
        }
        occupied.set(pos, 1);
        lastPos.set(a, pos + a);
        cout << pos;
        if (i < n-1) {
            cout << " ";
        }
    }
    cout <<endl;
    return 0;
}