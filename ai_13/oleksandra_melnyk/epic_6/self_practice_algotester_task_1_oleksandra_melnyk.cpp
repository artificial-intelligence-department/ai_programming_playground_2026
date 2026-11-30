//Всеукраїнська олімпіада 0071
#include <iostream>
#include <cstring>
using namespace std;
const int Max=100005;
char s[Max];

struct  Stack{
    int d[Max];
    int top=0;
    void push(int x){
        d[top++]=x;
    }
    int pop(){
        return d[--top];
    }
};
int main()
{
    cin>>s;
    int len=strlen(s);
    Stack st;
    int open[Max],close[Max],c=0;
    for (int i=0; i<len;i++){
        if (s[i]=='('){
            st.push(i+1);
        }
        else if (s[i]==')'){
            open[c]=st.pop();
            close[c]=i+1;
            c++;
        }
    }
    cout<<c<<"\n";
    for (int i=0; i<c; i++){
        cout<<open[i]<<" "<<close[i]<<"\n";
    }

}