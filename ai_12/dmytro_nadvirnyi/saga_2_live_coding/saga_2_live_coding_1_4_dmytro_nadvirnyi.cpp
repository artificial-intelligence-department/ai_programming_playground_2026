#include <iostream>
#include <string.h>
using namespace std;

struct Prescription{
    char name[21];
    int qty;
};

struct Deque{
    Prescription data[201];
    int head;
    int tail;
};

struct Pharmacy{
    Deque queue;
    int issued;
};

void initPharmacy(Pharmacy &p){
    p.queue.head=1000;
    p.queue.tail=1000;
    p.issued=0;
}

int waiting(Pharmacy &p){
    return p.queue.tail - p.queue.head;
}

void addOrdinary(Pharmacy &p, char * name, int qty){
    strcpy(p.queue.data[p.queue.tail].name , name);
    p.queue.data[p.queue.tail].qty = qty;
    p.queue.tail++;
}

void addUrgent(Pharmacy &p, char * name, int qty){
    p.queue.head--;
    strcpy(p.queue.data[p.queue.head].name, name);
    p.queue.data[p.queue.head].qty = qty;
}


void Give(Pharmacy &p){
    if(waiting(p)==0){
        cout<<"EMPTY\n";
    } else {cout<<p.queue.data[p.queue.head].name<<" "<<p.queue.data[p.queue.head].qty<<"\n";
    p.queue.head++;
    p.issued++;}
    
}


void stat(Pharmacy &p){
    cout<< p.issued<< " "<< waiting(p)<<"\n";

}


void printQueue(Pharmacy &p){
    int i;
    if(waiting(p)==0){
        cout<<"EMPTY\n";

    }
    else{
        for(i=p.queue.head;i< p.queue.tail; i++){
            cout<<p.queue.data[i].name<<" "<< p.queue.data[i].qty<<"\n";

        }
    }
}


int main(){
    int n, i, qty;
    char cmd[101];
    Pharmacy p;
    initPharmacy(p);
    do{cin>>n;}
    while(n<1||n>1000);
    for(i=0; i<n; i++){
        cin>> cmd;
        if(strcmp(cmd, "ADD")==0)
            (strcmp(cmd, "URGENT")==0){
                do{
                    cin>>name>>qty;

                } while(strlen(name)<1||strlen(name)>20||qty<1||qty>100);
                if(strcmp(cmd, "ADD"==0)){addOrdinary(p, name, qty);}else{addUrgent(p, name, qty);}
            }



            else if(strcmp(cmd, "GIVE")==0){
                Give(p);

            }
            else if(strcmp(cmd, "STAT")==0){stat(p);}
            else if(strcmp(cmd, "Print")==0){printQueue(p);}        }
    }

    return 0;
}

