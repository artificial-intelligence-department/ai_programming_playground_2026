#include <iostream>
#include <string>
using namespace std;
template <typename T>//воно треба на випадок якщо нам треба інший тип даних у масиві
class dynamicArr{
    private:
    T *arr;
    int size;
    int cap;
    void antiOverflow(int finalSize){//всі з якими не положено взаємодіяти в приват
    if(finalSize < cap)return;
    while(finalSize >= cap)cap *= 2;
        T *b = new T[cap];
        for(int i = 0; i<size; i++)b[i] = arr[i];
        delete[] arr;
        arr = b;
}
    public:
    dynamicArr(){
    size = 0;
    cap = 1;
    arr = new T[cap];
}//конструктор і деструктор
    ~dynamicArr(){
    delete[] arr;
}
void incert(int index, int N, T newArr[]){
    antiOverflow(size+N);
    for(int i = size-1; i>=index; i--){//зсув задом наперед щоб випадково нічого не перезаписати
        arr[i+N] = arr[i];
    }
    for(int i = 0; i<N; i++){
        arr[i+index] = newArr[i];
    }

    size += N;
}
void erase(int index, int N){
    for(int i = index; i+N < size; i++){//по факту теж зсув
        arr[i] = arr[i+N];
    }
    size -= N;
}
int arrSize(){
    return size;
}
int arrCap(){
    return cap;
}
int& operator[](int index){
    return arr[index];
}
friend ostream& operator<<(ostream &os, const dynamicArr<T> &d){//friend щоб могло тягнути з привату
    for(int i = 0; i<d.size; i++){
        if(i>0) os << " ";
        os << d.arr[i];
    }
    os <<endl;
    return os;
}
};
int main(){
    int Q = 0, index = 0, n = 0;
    dynamicArr<int> dArr;//щоб змінити тип достатньо змінити значення в <>
    string choice;
    cin >> Q;
    for(int i = 0; i<Q; i++){
        cin >> choice;
        if(choice == "insert"){
            cin >> index >> n;
            int *arr = new int[n];
            for(int i = 0; i<n; i++)cin >> arr[i];
            dArr.incert(index, n, arr);
            delete[] arr;
            cout <<endl;
        }else if(choice == "erase"){
            cin >> index >> n;
            dArr.erase(index, n);
            cout <<endl;
        }else if(choice == "size"){
            cout << dArr.arrSize() <<endl;
        }else if(choice == "capacity"){
            cout << dArr.arrCap() <<endl;
        }else if(choice == "get"){
            cin >> index;
            cout << dArr[index] <<endl;
        }else if(choice == "set"){
            int newNum;
            cin >> index >> newNum;
            dArr[index] = newNum;
        }else if(choice == "print"){
            cout << dArr <<endl;
        }
    }
    return 0;
}