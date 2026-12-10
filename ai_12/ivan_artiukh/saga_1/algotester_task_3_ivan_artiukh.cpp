#include <iostream>
#include <string>

using namespace std;

// 16. Своя структура даних - клітинка кросворду
struct Cell {
  char letter;
  bool keep = true;
};

int main() {
  int n, m;
  cin >> n >> m;

  // 7. Двовимірний масив для збереження вхідної таблиці символів розміром n x
  // m(саме cell)
  Cell grid[100][100];
  int rowCount[100][26] = {0};
  int colCount[100][26] = {0};

  for (int i = 0; i < n; ++i) {
    string row;
    cin >> row;
    for (int j = 0; j < m; ++j) {
      char c = row[j];
      grid[i][j].letter = c;
      rowCount[i][c - 'a']++;
      colCount[j][c - 'a']++;
    }
  }

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      int idx = grid[i][j].letter - 'a';
      if (rowCount[i][idx] > 1 || colCount[j][idx] > 1) {
        grid[i][j].keep = false;
      }
    }
  }

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (grid[i][j].keep) {
        cout << grid[i][j].letter;
      }
    }
  }
  cout << '\n';

  return 0;
}
