/*
Algotester Лабораторна робота №5, Завдання №2, Варіант №2.
Цебуля Вадим
ШІ-12
*/

#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main(){
	int n, m;
	cin >> n >> m;

	vector<string> cave(n);
	for (int i = 0; i < n; i++){
		cin >> cave[i];
	}

	for (int j = 0; j < m; j++){
		int pos = n - 1;
		for (int i = n - 1; i >= 0; i--){
			if (cave[i][j] == 'X'){
				pos = i - 1;
			} else if (cave[i][j] == 'S'){
				char temp = cave[i][j];
				cave[i][j] = cave[pos][j];
				cave[pos][j] = temp;
				pos--;
			}
		}
	}

	for (int i = 0; i < n; i++){
		cout << cave[i] << endl;
	}
	return 0;
}