#include <iostream>
using namespace std;

int main(){
	int n;
	cin >> n;
	long long *a = new long long[n];
	for (int i = 0; i < n; i++) cin >> a[i];
	long long b;
	cin >> b;
	long long *c = new long long[n];
	for (int i = 0; i < n; i++) cin >> c[i];

	long long *best = new long long[n];
	for (int i = 0; i < n; i++) best[i] = c[i];

	long long answer = -1;
	for (int k = 0; k < n; k++){       
		if (k > 0){
			for (int i = 0; i < n; i++){
				long long price = c[(i + k) % n];
				if (price < best[i]) best[i] = price;
			}
		}
		long long total = k * b;       
		for (int i = 0; i < n; i++) total += a[i] * best[i];
		if (answer == -1 || total < answer) answer = total;
	}

	cout << answer << endl;
	delete[] a;
	delete[] c;
	delete[] best;
	return 0;
}