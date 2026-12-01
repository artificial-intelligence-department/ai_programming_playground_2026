#include <iostream>
#include <string>

struct dArray{
    int *a = new int[1];
    int size = 0;
    int cap = 1;

    int& operator[](int index){
        return a[index];
    }

    const int& operator[](int index) const {
        return a[index];
    }

    void insert(int index, const int *vals, int n){
        if(size + n >= cap){
            int new_cap = cap;
            while(new_cap <= size + n){
                new_cap *= 2;
            }
            int *a_n = new int[new_cap];

            for(int i = 0; i < index; i++){
                a_n[i] = a[i];
            }

            for(int i = 0; i < n; i++){
                a_n[index + i] = vals[i];
            }

            for(int i = index; i < size; i++){
                a_n[i + n] = a[i];
            }
            delete[] a;
            a = a_n;
            cap = new_cap;
        } else {
            int *temp = new int[size + n];
            for(int i = 0; i < index; i++){
                temp[i] = a[i];
            }
            for(int i = 0; i < n; i++){
                temp[i + index] = vals[i];
            }
            for(int i = index; i < size; i++){
                temp[i + n] = a[i];
            }
            for(int i = 0; i < size + n; i++){
                a[i] = temp[i];
            }
            delete[] temp;
        }
        size += n;  
    }

    void erase(int index, int n){
        for(int i = index; i + n < size; i++){
            a[i] = a[i + n];
        }
        size -= n;
    }
};

std::ostream& operator<<(std::ostream& os, const dArray& arr){
    for(int i = 0; i < arr.size; i++){
        os << arr[i] << " ";
    }
    return os;
}


int main(){
    int Q;
    std::cin >> Q;
    std::string s;
    int n, index;
    dArray dArr;

    for(int i = 0; i < Q; i++){
        std::cin >> s;

        if(s == "insert"){
            std::cin >> index;
            std::cin >> n;
            int *vals = new int[n];
            for(int j = 0; j < n; j++){
                std::cin >> vals[j];
            }
            dArr.insert(index, vals, n);
            delete[] vals; 
        } else if (s == "erase"){
            std::cin >> index >> n;
            dArr.erase(index, n);
        } else if (s == "size"){
            std::cout << dArr.size << '\n';
        } else if (s == "capacity"){
            std::cout << dArr.cap << '\n';
        } else if(s == "get"){
            int x;
            std::cin >> x; 
            std::cout << dArr[x] << '\n';
        } else if(s == "set"){
            int x, y;
            std::cin >> x >> y;
            dArr[x] = y;
        } else if(s == "print"){
            std::cout << dArr << '\n';
        }
    }

    return 0;
}