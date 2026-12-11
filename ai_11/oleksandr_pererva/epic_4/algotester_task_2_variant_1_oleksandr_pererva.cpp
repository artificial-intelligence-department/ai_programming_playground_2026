/*
Lab 2v1
Перерва Олександр
ШІ-11
*/
#include <iostream>

using namespace std;

int main(){
    int N;
    cin>>N;
    int* r=new int[N];
    for(int i=0;i<N;i++){
        cin>>r[i];
    }

    int m;
    if(N==1 || N==2){
        m=0;
        cout<<m<<endl;;
     return 0;
    }
    for(int i = 0; i < N - 1; i++){
        for(int j = 0; j < N - 1 - i; j++){
            if(r[j] > r[j + 1]){
                int t = r[j];
                r[j] = r[j + 1];
                r[j + 1] = t;
            }
        }
    }
    int min=r[0],max=r[N-1];
    int min_count = 0, max_count = 0;
    for(int i = 0; i < N; i++){
        if(r[i] == min) min_count++;
        if(r[i] == max) max_count++;
    }
    if(min_count == 1 && max_count != 1){
        min = r[1];
    }
    if(max_count == 1 && min_count != 1){
        max = r[N-2];
    }
    if(min_count == 1 && max_count == 1){
        if(r[N-2] - min > max - r[1]) min = r[1];
        else max = r[N - 2];
    }
    m = max - min;
    cout<<m<<endl;
    delete[] r;
    r = nullptr;  
}