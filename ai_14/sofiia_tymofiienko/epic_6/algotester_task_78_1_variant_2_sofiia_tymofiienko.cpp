#include <iostream>
#include <string>
using namespace std;
struct DynamicArray{
    int* data;
    int sz;
    int cap;
    DynamicArray(){
        sz = 0;
        cap = 1;
        data = new int[cap];
    }
    ~DynamicArray(){
        delete[] data;
    }
    int size() const{
        return sz;
    }
    int capacity() const{
        return cap;
    }
    void insert(int index, const int* arr, int n){
        if (sz + n >= cap) {
            int newCap = cap;
            while (newCap <= sz + n) {
                newCap *= 2;
            }
            int* newData = new int[newCap];
            for (int i = 0; i < index; i++){
                newData[i] = data[i];
            }
            for (int i = 0; i < n; i++){
                newData[index + i] = arr[i];
            }
            for (int i = index; i < sz; i++){
                newData[i + n] = data[i];
            }
            delete[] data;
            data = newData;
            cap = newCap;
        } else {
            for (int i = sz - 1; i >= index; i--){
                data[i + n] = data[i];
            }
            for (int i = 0; i < n; i++){
                data[index + i] = arr[i];
            }
        }
        sz += n;
    }
    void erase(int index, int n){
        for (int i = index; i + n < sz; i++){
            data[i] = data[i + n];
        }
        sz -= n;
    }
    int& operator[](int index){
        return data[index];
    }
    const int& operator[](int index) const{
        return data[index];
    }
};
ostream& operator<<(ostream& out, const DynamicArray& arr){
    for (int i = 0; i < arr.size(); i++){
        out << arr[i];
        if (i + 1 < arr.size()){
            out << " ";
        }
    }
    return out;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    if (!(cin >> q)) return 0;
    DynamicArray arr;
    for (int i = 0; i < q; i++){
        string cmd;
        cin >> cmd;
        if (cmd == "insert"){
            int index, n;
            cin >> index >> n;
            int* temp = new int[n];
            for (int j = 0; j < n; j++){
                cin >> temp[j];
            }
            arr.insert(index, temp, n);
            delete[] temp;
        }
        else if (cmd == "erase"){
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        }
        else if (cmd == "size"){
            cout << arr.size() << "\n";
        }
        else if (cmd == "capacity"){
            cout << arr.capacity() << "\n";
        }
        else if (cmd == "get"){
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        }
        else if (cmd == "set"){
            int index, val;
            cin >> index >> val;
            arr[index] = val;
        }
        else if (cmd == "print"){
            cout << arr << "\n";
        }
    }
    return 0;
}
