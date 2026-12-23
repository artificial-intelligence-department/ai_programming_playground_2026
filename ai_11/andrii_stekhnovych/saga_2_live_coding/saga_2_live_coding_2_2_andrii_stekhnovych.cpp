#include <iostream>
using namespace std;
int main() {
    int n, L;
    cin >> n >> L;
    if (n<1 || n>2000) {
        cout << "Incorrect n!";
        return 1;
    }
    if (L<1 || L>1000000) {
        cout << "Incorrect L!";
        return 1;
    }
    int* arr = new int[n];
    for(int i =0; i<n; i++) {
        int t;
        cin >> t;
        if (t<1 || t>10000) {
            cout << "Incorrect t["<<i+1<<"]!";
            return 1;
        }
        arr[i]=t;
    }
    int max_q = 0;
    int max_w = 0;
    int max_index =0;
    for (int i = 0; i<n; i++) {
        int tmp_q = 0;
        int tmp_sum = 0;
        for (int j=i; j<n; j++) {
            if (tmp_sum + arr[j] <= L) {
                tmp_q++;
                tmp_sum+=arr[j];
            } else {
                break;
            }
            if(tmp_q > max_q) {
                max_q = tmp_q;
                max_w = tmp_sum;
                max_index = i;
            }
        }
    }
    if(max_w>0) {
        max_index++;
    }
    
    cout << max_q << " " << max_index << endl;
    cout << max_w << endl;
    delete[] arr;
    arr = nullptr;
    return 0;
}