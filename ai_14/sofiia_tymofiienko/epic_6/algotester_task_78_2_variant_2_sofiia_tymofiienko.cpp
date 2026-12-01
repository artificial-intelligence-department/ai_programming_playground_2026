#include <iostream>
#include <string>
using namespace std;
template <typename T>
class DynamicArray{
    private:
    T* data;
    int sz;
    int cap;
    public:
    DynamicArray(){
        sz=0; 
        cap=1;
        data=new T[cap];
        }
        ~DynamicArray(){
            delete[] data;
        }
        int size(){
            return sz;
        } 
        int capacity(){
        return cap;
        }
            T& operator[](int index){
        return data[index];
    }
friend ostream& operator<<(ostream& os, const DynamicArray<T>& arr){
    for (int i=0; i<arr.sz; i++){
        os<<arr.data[i];
        if (i+1<arr.sz){
            os<<" ";
        }
    }
    return os;
}
void insert (int index, T* values, int n){
    while (cap<=sz+n){
        cap*=2;
    }
    T* newData = new T[cap];
    for (int i=0; i<index; i++){
        newData[i]=data[i];
    }
    for (int i=0; i<n; i++){
        newData[index+i]=values[i];
    }
    for (int i=index; i<sz; i++){
        newData[i+n]=data[i];
    }
    delete[] data;
    data=newData;
    sz+=n;
}
    void erase (int index, int n){
        for (int i=index; i<sz-n; i++){
            data[i]=data[i+n];
        }
        sz -=n;
    }
};
int main(){
int Q;
string cmnd;
cin>>Q;
DynamicArray<int>arr;
for (int i=0; i<Q; i++){
    cin>>cmnd;
    if (cmnd=="insert"){
        int index, n;
        cin>>index;
        cin>>n;
    int *values=new int[n];
    for (int j=0; j<n; j++){
        cin>>values[j];
    }
    arr.insert(index, values, n);
        delete[] values;
}
else if (cmnd=="erase"){
    int index, n;
    cin>>index;
    cin>>n;
    arr.erase(index, n);
}
else if(cmnd=="size"){
    cout<<arr.size()<<endl;
}
else if(cmnd=="capacity"){
    cout<<arr.capacity()<<endl;
}
else if(cmnd=="get"){
    int index;
    cin>>index;
    cout<<arr[index]<<endl;
}
else if(cmnd=="set"){
    int index, val;
    cin>>index;
    cin>>val;
    arr[index]=val;
}
else if (cmnd=="print"){
    cout<<arr<<endl;
}
}
    return 0;
}
