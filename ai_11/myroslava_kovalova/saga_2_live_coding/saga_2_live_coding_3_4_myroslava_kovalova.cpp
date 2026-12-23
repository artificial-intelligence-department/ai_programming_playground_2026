#include <iostream>
#include<cstring>

using namespace std;



struct Queue {
    char names[1000][21]={};
    int start = 0;
    int count = 0;
};

struct Stall{
    Queue q;
    int done = 0;
    int regect = 0;
};
bool addToQueue(Stall&st, int K){
    if(st.q.count==K){
        return false;
    }else {
        return true;
    }
}
void arrive(Stall &st, char* cstm_name){
    strcpy(st.q.names[st.q.start+st.q.count], cstm_name);
    st.q.count++;
}
void serve(Stall &st){
    if(st.q.count==0){
        cout<<"EMPTY"<<endl;
        return;
    }
    cout<<st.q.names[st.q.start]<<endl;
    st.q.start++;
    st.q.count--;
    st.done++;
}
void stat(Stall &st){
    cout<<st.done<<" "<<st.regect<<endl;
}
int main(){

    int K, n;
    do{
        cin>>K;
    }while(K<1 || K>100);
    do{
        cin>>n;
    }while(n<1 || n>1000);
    Stall st;
    char choice[7]={};
    char cst_name[21]={};
    for(int i = 0; i<n; i++){
        cin>>choice;
        if(strcmp(choice, "ARRIVE")==0){
            cin>>cst_name;
            if(addToQueue(st,K)){
              arrive(st,cst_name);
            }else{
                cout<<"FULL\n";
                st.regect++;
            }
        }else if (strcmp(choice, "SIZE")==0){
            cout<<st.q.count<<endl;
        }else if(strcmp(choice, "STAT")==0){
            stat(st);
        }else if(strcmp(choice, "SERVE")==0){
            serve(st);
        }else if(strcmp(choice, "PRINT")==0){
            for (int i = st.q.start; i<st.q.start+st.q.count;i++){
             cout<<st.q.names[i]<<" ";
            }
            cout<<"\n";
        }
    }
}