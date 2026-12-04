#include <iostream>
#include <cmath>

using namespace std;

bool isSquare(long long x){
	if (x < 0) return false;
	long long r = (long long)sqrt((double)x);
	while (r * r > x) r--;
	while ((r + 1) * (r + 1) <= x) r++;
	return r * r == x;
}

int main(){
	long long n;
	cin >> n;

	if (isSquare(n)){
		cout << 1 << endl;
		return 0;
	}

	for (long long a = 1; a * a <= n; a++){
		if (isSquare(n - a * a)){
			cout << 2 << endl;
			return 0;
		}
	}

	for (long long a = 1; a * a <= n; a++){
		for (long long b = a; a * a + b * b <= n; b++){
			if (isSquare(n - a * a - b * b)){
				cout << 3 << endl;
				return 0;
			}
		}
	}
	// Теорема Лагранжа: будь-яке число — сума не більше 4 квадратів
	cout << 4 << endl;
	return 0;
}