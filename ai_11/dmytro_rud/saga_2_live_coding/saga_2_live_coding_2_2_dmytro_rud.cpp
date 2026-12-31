#include<iostream>


using namespace std;

int main() {
    int n,L;
    int arr[2000];
    cin >> n >> L;
    if (n < 1 || n > 2000 || L < 1 || L > 1000000 ) {
        cout << "error" << "\n";  
        return 1;
    }
    for (int i = 0; i < n;i++) {
        cin >> arr[i];
        int t = arr[i];
        if (t < 1 || t > 10000 ) {
            cout << "error" << "\n";
            return 1;
        }
    }
    int d[2000];
    int maxcount = 0;
    int max = 0;
    int ind = 0;
    for (int i = 0;i < n;i++) {
        int count = 0;
        int sum = 0;
        for(int j = i;j < n;j++) {
            if ((sum + arr[j]) <= L) {
                sum += arr[j];
                count++;
            }
            
            if(count > maxcount) {
                maxcount = count;
                max = sum;
                ind = i+1;
                d[i] = count;
            }
            if ((sum + arr[j]) > L) {
                break;
            }
            
        }
    }
    cout << maxcount << " " << ind << "\n";
    cout << max << "\n";



}