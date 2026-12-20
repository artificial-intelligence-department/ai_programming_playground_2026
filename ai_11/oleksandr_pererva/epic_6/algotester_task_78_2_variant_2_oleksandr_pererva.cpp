/*
Algotester task 78 (2)
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <cstring>

using namespace std;

class Arr{
private:
    int *data;
    int size;
    int capacity;

public:
    Arr(){
        size = 0;
        capacity = 1;
        data = new int[capacity];
    }
    ~Arr(){
        delete[] data;
    }
    Arr(const Arr &) = delete;
    Arr &operator=(const Arr &) = delete;
    int getSize() const{
        return size;
    }
    int getCapacity() const{
        return capacity;
    }
    void insert(int index, const int *part, int n){
        int newSize = size + n;
        if(newSize >= capacity){
            int newCapacity = capacity;
            while(newCapacity <= newSize){
                newCapacity *= 2;
            }
            int *temp = new int[newCapacity];
            for(int i = 0; i < size; i++){
                temp[i] = data[i];
            }
            delete[] data;
            data = temp;
            capacity = newCapacity;
        }
        for(int i = size - 1; i >= index; i--){
            data[i + n] = data[i];
        }
        for(int i = 0; i < n; i++){
            data[index + i] = part[i];
        }
        size = newSize;
    }

    void erase(int index, int n){
        for(int i = index; i < size - n; i++){
            data[i] = data[i + n];
        }
        size -= n;
    }

    int &operator[](int index){
        return data[index];
    }

    friend ostream &operator<<(ostream &os, const Arr &arr);
};

ostream &operator<<(ostream &os, const Arr &arr){
    for(int i = 0; i < arr.size; i++){
        if(i > 0) os<<' ';
        os<<arr.data[i];
    }
    return os;
}

int main(){
    int q;
    cin>>q;
    Arr arr;
    char command[16];
    for(int k = 0; k < q; k++){
        cin>>command;
        if(strcmp(command, "insert") == 0){
            int index, n;
            cin>>index>>n;
            int *part = new int[n];
            for(int i = 0; i < n; i++){
                cin>>part[i];
            }
            arr.insert(index, part, n);
            delete[] part;
        } else if(strcmp(command, "erase") == 0){
            int index, n;
            cin>>index>>n;
            arr.erase(index, n);
        } else if(strcmp(command, "size") == 0){
            cout<<arr.getSize()<<'\n';
        } else if(strcmp(command, "capacity") == 0){
            cout<<arr.getCapacity()<<endl;
        } else if(strcmp(command, "get") == 0){
            int index;
            cin>>index;
            cout<<arr[index]<<endl;
        } else if(strcmp(command, "set") == 0){
            int index, value;
            cin>>index>>value;
            arr[index] = value;
        } else if(strcmp(command, "print") == 0){
            cout<<arr<<endl;
        }
    }
}