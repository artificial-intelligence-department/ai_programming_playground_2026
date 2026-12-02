/*
Алготестер 4_1, варіант 3
Нечай Артем
ШІ-12
*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> vec(n);
    
    for (int i = 0; i < n; ++i)
        scanf("%d", &vec[i]);

    vector<int>::iterator first_not_0 = partition(vec.begin(), vec.end(), [](int x) {
        return x % 3 == 0;
    });

    vector<int>::iterator first_not_1 = partition(first_not_0, vec.end(), [](int x) {
        return x % 3 == 1;
    });

    sort(vec.begin(), first_not_0);

    sort(first_not_0, first_not_1, [](int a, int b) {
        return a > b;
    });

    sort(first_not_1, vec.end());

    vector<int>::iterator last = unique(vec.begin(), vec.end());
    vec.erase(last, vec.end());

    printf("%zu\n", vec.size());

    for (int i = 0; i < vec.size(); ++i) 
        printf("%d ", vec[i]);

    return 0;
}
