#include <iostream>
using namespace std;

void oneShelf(int m, int* a,int &free, int &inln) {
    int tempMax=0;
    for (int i = 0; i < m; i++)
    {
        if (*(a+i)=='.') {
            free++;
            tempMax++;
        } else {
            if (tempMax>inln) {inln=tempMax;}
            tempMax=0;
        }
    }
}


int main() {
    int n,m;
    cin>>n>>m;
    int* a = new int(n);
    for (int i = 0; i < n; i++)
    {
        int* a = new int(m);
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char temp;scanf(" %c",&temp);
            if (temp!='X' &&temp!='.') {
                return 1;
            }
            *((a+i)+j)=temp;
        }
    }

    for (int i = 0; i < n; i++) {
        int free=0, inln=0;
        oneShelf(m,a+i,free,inln);
        cout<<free<<" "<<inln<<"\n";
    }
    

    
    return 0;
}