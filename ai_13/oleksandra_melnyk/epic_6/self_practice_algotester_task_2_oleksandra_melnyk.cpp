//Їдальня 1622
#include <iostream>
#include <cstring>
using namespace std;
struct dish{
    char name[11];
    int w;
};
int main(){
    int n;
    cin>>n;
    dish menu[1000];
    for (int i=0; i<n; i++){
        cin>>menu[i].name>>menu[i].w;
    }
    dish best[1000];
    int c=0;
    for (int i=0; i<n; i++){
        bool found=false;
        for (int j=0; j<c; j++){
            if (strcmp(best[j].name, menu[i].name)==0){
                if (menu[i].w>best[j].w){
                    best[j].w=menu[i].w;
                }
                found=true;
                break;
            }        
        }
        if (!found){
            best[c]=menu[i];
            c++;
        }
    }
    int sum=0;
    for (int j=0; j<c; j++){
        sum+=best[j].w;
    }
    cout<<sum<<endl;
}