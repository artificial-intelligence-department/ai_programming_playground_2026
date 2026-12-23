#include <iostream>

using namespace std;

int main(){
    long n,L;
    if(!(cin>>n>>L)){
        return 1;
    }
    long *arr=new long[n];
    
    for (long i = 0; i < n; i++)
    {
        if(!(cin>>arr[i])){
        return 1;
    }
        
    }
    long long streak=0;
    long counter=0;
    long long max_streak=0;
    long max_counter=0;
    long max_index=-1;
    for (long i = 0; i < n; i++)
    {
        counter=0;
        streak=arr[i];
        if(arr[i]<=L){
            counter++;
        }else{
            continue;
        }
        for (long j = i+1; j < n; j++)
        {
            
            if((streak+arr[j])<=L){
                counter++;
                streak+=arr[j];
            }else{
                break;
            }
        }
        if(max_counter<counter){
            max_counter=counter;
            max_index=i;
            max_streak=streak;
        }
    }
    
    max_index++;
    cout<<max_counter<<" "<<max_index<<endl<<max_streak;
    delete []arr;
    return 0;
}