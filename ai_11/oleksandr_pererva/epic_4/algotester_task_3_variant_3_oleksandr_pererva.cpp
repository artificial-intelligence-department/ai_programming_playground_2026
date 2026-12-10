/*
Lab 3v3
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <string>

using namespace std;

int main(){
    string s;
    cin>>s;
    char c=s[0];
    int count=1;
    if(s.length()==1){
        if(count==1) cout<<c;
        else cout<<c<<count;
        return 0;
    }
    for(int i=1;i<s.length();i++){
        if(c==s[i]){
            count++;
            c=s[i];
        } 
        else{
            if(count==1) cout<<c;
            else cout<<c<<count;
            c=s[i];
            count=1;
        }
    }
    if(count==1) cout<<c<<endl;
    else cout<<c<<count<<endl;
}