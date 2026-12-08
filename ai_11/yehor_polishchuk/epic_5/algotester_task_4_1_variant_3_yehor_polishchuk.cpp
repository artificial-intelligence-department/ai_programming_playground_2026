#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int a[1005];

int main() {
    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) cin >> a[i];

    vector<int> g[3];
    for (int i = 1; i <= N; i++) g[a[i] % 3].push_back(a[i]);

    sort(g[0].begin(), g[0].end());
    sort(g[1].begin(), g[1].end());
    reverse(g[1].begin(), g[1].end());
    sort(g[2].begin(), g[2].end());

    vector<int> res;
    for (int k = 0; k < 3; k++)
        res.insert(res.end(), g[k].begin(), g[k].end());

    res.erase(unique(res.begin(), res.end()), res.end());

    cout << res.size() << "\n";
    for (size_t i = 0; i < res.size(); i++)
        cout << res[i] << " ";
    cout << "\n";

    return 0;
}