#include <iostream>
using namespace std;
struct  Queue
{
    char names[100][21];
    int head;
    int count;
    int capacity;
    
};
struct Stall{
    Queue q;
    int people_served;
};
bool enque(Queue &q, const char *names){
    if(q.count == q.capacity){
        return false;
    }
}
int main(){

    return 0;
}