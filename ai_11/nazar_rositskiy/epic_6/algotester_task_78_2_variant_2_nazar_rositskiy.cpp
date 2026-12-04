#include <iostream>

using namespace std;

template <typename T>
class DynamicArray{
public:    
    T* data;
    int sz;
    int cap;

    DynamicArray() {
        sz = 0;
        cap = 1;
        data = new T[cap];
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

    int& operator[](int index) {
        return data[index];
    }

    void erase(int index, int n){
        for (int i = index + n; i < sz; i++) {
            data[i - n] = data[i];
        }
        sz = sz - n;
    }

    void grow(int new_sz){
        while (cap <= new_sz) {
            cap = cap*2;
        }

        int* new_data = new int[cap];

        for(int i = 0; i < sz; i++){
            new_data[i] = data[i];
        }

        delete[] data;

        data = new_data;
    }

    void insert(int index, int n, int* arr) {
        if (n > 0 && sz + n >= cap) {
            grow(sz + n);
        }
        
        for (int i = sz - 1; i >= index; --i) {
            data[i + n] = data[i];
        }
        
        for (int i = 0; i < n; ++i) {
            data[index + i] = arr[i];
        }
        
        sz = sz +n;
    }
};

template <typename T>
ostream& operator<<(ostream &os, const DynamicArray<T> &arr) {
    for(int i = 0; i < arr.sz; i++){
        os << arr.data[i] << " ";
    }
    cout << endl;
    return os;
}


int main(){
    int q;
    cin >> q;

    DynamicArray<int> arr;

    while(q--){
        string command;
        cin >> command;

        if(command == "insert"){
            int n, index;
            cin >> index >> n;
            
            int* insert_arr = new int[n];

            for(int i = 0; i < n; i++){
                cin >> insert_arr[i];
            }
            arr.insert(index, n, insert_arr);

            delete[] insert_arr;

        } else if(command == "erase"){

            int index, n;
            cin >> index >> n;
            arr.erase(index, n);

        } else if(command == "size"){

            cout << arr.size() << endl;

        } else if(command == "capacity"){

            cout << arr.capacity() << endl;

        } else if(command == "get"){

            int index;
            cin >> index;
            cout << arr[index] << endl;

        } else if(command == "set"){

            int index, element;
            cin >> index >> element;
            arr[index] = element;

        } else if(command == "print"){
            cout << arr << endl;
        }

    }
}