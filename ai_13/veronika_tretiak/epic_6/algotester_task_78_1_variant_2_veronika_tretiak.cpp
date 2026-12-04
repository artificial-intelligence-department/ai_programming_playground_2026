/*
Задача: Лабораторна робота Algotester №78, 1
Автор: Вероніка Третяк
Варіант: №2
*/
#include <iostream>
#include <cstring>

using namespace std;

struct DynamicArr{
    int* data;
    int size;
    int capacity;
    int& operator[](int index){
        return data[index];
    }
};

void createArr(DynamicArr& arr);
void resizeArr(DynamicArr& arr);
void insert(DynamicArr& arr, int index, int n);
void erase(DynamicArr& arr, int index, int n);
ostream& operator<<(ostream& out, const DynamicArr& arr);
void destroyArr(DynamicArr& arr);

int main(){
int Q;
cin >> Q;
DynamicArr arr;
createArr(arr);
for(int q = 0; q < Q; q++){
    char command[20];
    cin >> command;
    if(strcmp(command, "insert") == 0){
        int index, n;
        cin >> index >> n;
        insert(arr, index, n);
    }
    else if(strcmp(command, "erase") == 0){
        int index, n;
        cin >> index >> n;
        erase(arr, index, n);
    }
    else if(strcmp(command, "size") == 0){
        cout << arr.size << '\n';
    }
    else if(strcmp(command, "capacity") == 0){
        cout << arr.capacity << '\n';
    }
    else if(strcmp(command, "get") == 0){
        int index;
        cin >> index;
        cout << arr[index] << '\n';
    }
    else if(strcmp(command, "set") == 0){
        int index, value;
        cin >> index >> value;
        arr[index] = value;
    }
    else if(strcmp(command, "print") == 0){
        cout << arr << '\n';
    }
}
destroyArr(arr);
return 0;
}
void createArr(DynamicArr& arr){
    arr.data = new int[1];
    arr.size = 0;
    arr.capacity = 1;
}
void resizeArr(DynamicArr& arr) {
    int newCapacity = arr.capacity * 2;

    int* newData = new int[newCapacity];

    for (int i = 0; i < arr.size; i++) {
        newData[i] = arr.data[i];
    }

    delete[] arr.data;

    arr.data = newData;
    arr.capacity = newCapacity;
}
void insert(DynamicArr& arr, int index, int n) {
    while (arr.size + n >= arr.capacity) {
        resizeArr(arr);
    }

    for (int i = arr.size - 1; i >= index; i--) {
        arr.data[i + n] = arr.data[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> arr.data[index + i];
    }

    arr.size += n;
}
void erase(DynamicArr& arr, int index, int n){
    for(int i = index; i < arr.size - n; i++){
        arr.data[i] = arr.data[i + n];
    }
    arr.size -= n;
}
ostream& operator<<(ostream& out, const DynamicArr& arr){
    for(int i = 0; i < arr.size; i++){
        if(i > 0){
            out << " ";
        }
        out << arr.data[i];
    }
    return out;
}
void destroyArr(DynamicArr& arr){
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}