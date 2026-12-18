#include <iostream>
#include <algorithm>

using namespace std;

void c_out(int a[], int e, bool last){
    cout << e << "\n";
    for(int i = 0; i < e; i++){
        if(i) cout<<" ";
        cout<<a[i];
    }
    cout << "\n";
    if(!last) cout<<endl;
}

int main(){
    int n, m;
    int a[100], b[100], res[200];
    cin>>n;
    for(int i = 0; i < n; i++) cin>>a[i];
    cin>>m;
    for(int i = 0; i < m; i++) cin>>b[i];
    sort(a, a + n);
    sort(b, b + m);
    int c = set_difference(a, a + n, b, b + m, res) - res;
    c_out(res, c, false);
    c = set_difference(b, b + m, a, a + n, res) - res;
    c_out(res, c, false);
    c = set_intersection(a, a + n, b, b + m, res) - res;
    c_out(res, c, false);
    c = set_union(a, a + n, b, b + m, res) - res;
    c_out(res, c, false);
    c = set_symmetric_difference(a, a + n, b, b + m, res) - res;
    c_out(res, c, true);
}