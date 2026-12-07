#include <iostream>

using namespace std;

struct Company
{
    int num;
    int length;
};

void quickSort(Company *a, int l, int r)
{
    int p = a[(l+r)/2].length;
    int i = l;
    int j = r;
    while (i <= j)
    {
        while (a[i].length < p)
        {
            i++;
        }
        while (p < a[j].length)
        {
            j--;
        }
        if (i <= j)
        {
            Company t = a[i];
            a[i] = a[j];
            a[j] = t;
            i++;
            j--;
        }
    }
    if (l < j) quickSort(a, l, j); //Пункт 12 - рекурсія - для сортування
    if (i < r) quickSort(a, i, r);
}

int main()
{
    int n = 0;
    cin >> n;

    Company* companies = new Company[n];

    for (int i = 0; i < n; i++)
    {
        companies[i].num = i + 1;
        cin >> companies[i].length;
    }

    quickSort(companies, 0, n - 1);

    for (int i = 0; i < n; i++)
    {
        cout << companies[i].num << " ";
    }
    cout << endl;

    delete[] companies;
    companies = nullptr;

    return 0;
}