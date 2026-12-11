#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++){
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    long long answer = 0;
    for (int i = 0; i < n / 2; i++){
        answer -= a[i];
    }
    for (int i = n / 2; i < n; i++){
        answer += a[i];
    }

    cout << answer << endl;
    return 0;
}