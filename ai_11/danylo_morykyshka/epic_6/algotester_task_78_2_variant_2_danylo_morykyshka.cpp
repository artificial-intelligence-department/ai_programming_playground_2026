#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

template <typename T>
class DynArray{
    T* data;
    int sz;
    public:
    int cap;
    int size() const
    {
        return sz;
    }
    int capacity() const 
    {
        return cap;
    }
    void ensureCapacity(int need){
        if(cap > need){
            return ;
        }
        int newCap = cap;
        if(newCap == 0){
            newCap = 1;
        }
        while (newCap <= need)
        {
            newCap *= 2;
        }
        T* tmp = new int[newCap];
        for(int  i = 0;i < sz;i++){
            tmp[i] = data[i];
        }
        delete[] data;
        data = tmp;
        cap = newCap;
    }
    T& operator[](int i)
    {
        return data[i];
    }
    void insert(int index, const T* arr, int n)
    {
        ensureCapacity(size() + n);
        for (int k = sz- 1; k >= index; k--)
        {
            data[k + n] = data[k];
        }
        
        for(int t = 0;t < n;t++){
            data[index + t] = arr[t];
        }
        sz += n;
    }
    void erase(int index,int n)
    {
        for(int i = index;i + n <= sz - 1;i++)
        {
            data[i] = data[i + n];
        }
        sz -= n;
    }
    DynArray() : data(new T[1]), sz(0), cap(1) {}
    ~DynArray() {delete[] data; }
    DynArray(const DynArray&) = delete;
    DynArray& operator=(const DynArray&) = delete;
    friend ostream& operator <<(ostream& os, const DynArray& a)
    {
    for(int i = 0;i < a.size();i++){
        os << a.data[i] << " ";
    }
    return os;
    }
};

int main()
{
    DynArray<int> a;
    int q;
    cin >> q;
    char cmd[16];
    while (q > 0)
    {
        cin >> setw(16) >> cmd;
        if(strcmp(cmd, "size") == 0){
            cout << a.size() << '\n';
        }
        else if(strcmp(cmd, "capacity") == 0){
            cout << a.capacity() << '\n';
        }
        else if(strcmp(cmd, "print") == 0){
                cout << a << '\n';   
        }
        else if(strcmp(cmd, "insert") == 0){
            int index;
            int n;
            cin >> index >> n;
            int* tmp = new int[n];
            for (int i = 0; i < n; i++)
            {
                cin >> tmp[i];
            }
            a.insert(index, tmp, n);
            delete[] tmp;
        }
        else if(strcmp(cmd, "get") == 0){
            int index;
            cin >> index;
            cout << a[index] << "\n";
        }
        else if(strcmp(cmd, "set") == 0){
            int i;
            cin >> i;
            int v;
            cin >> v;
            a[i] = v;
        }
        else if(strcmp(cmd, "erase") == 0){
            int index;
            int n;
            cin >> index >> n;
            a.erase(index, n);
        }
        q--;
    }
    return 0;
}