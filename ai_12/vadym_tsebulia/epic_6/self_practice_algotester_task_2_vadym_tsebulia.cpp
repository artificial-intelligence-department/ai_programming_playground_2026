#include <iostream>
using namespace std;

int main(){
	int n;
	cin >> n;
	int *x = new int[n];
	for (int i = 0; i < n; i++){
		cin >> x[i];
	}
	int p;
	cin >> p;

        int l = p, r = p;
	int lifted = 0;

        for (int i = 0; i < n; i++){
	int a = x[i], b = (int)x[i] + 1;
	if (b >= l && a <= r){
		lifted++;
		if (a < l) l = a;
		if (b > r) r = b;
		}
	}
	cout << lifted << endl;
	delete[] x;
	return 0;
}