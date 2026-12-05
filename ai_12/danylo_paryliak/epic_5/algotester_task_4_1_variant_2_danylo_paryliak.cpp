#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){

int n;
int k;

cin >> n;
cin >> k;

vector<int> a(n);
for(int i = 0; i < n;i++){
    cin >> a[i];
}

sort(a.begin(),a.end());
auto last = unique(a.begin(),a.end());
a.erase(last, a.end());

k = k % a.size();
rotate(a.begin(), a.begin() + k, a.end());

cout << a.size() <<endl;
for(int i = 0; i < a.size();i++){
cout << a[i]<< " ";
}
return 0;
}