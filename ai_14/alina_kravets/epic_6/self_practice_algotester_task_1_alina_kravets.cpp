/*Офісна Вулиця. Частина 2
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

struct Company
{
    int num;
    int length;
    int work;
};

bool operator< (Company a, Company b)
{
    int a_l = a.length * b.work;
    int b_l = b.length * a.work;
    if (a_l != b_l) return a_l < b_l;
    return a.num < b.num;
}

void quickSort(Company *a, int l, int r)
{
    int m = l + (r - l)/2;
    if (a[m] < a[l])
    {
        Company t = a[m];
        a[m] = a[l];
        a[l] = t;
    }
    if (a[r] < a[l])
    {
        Company t = a[r];
        a[r] = a[l];
        a[l] = t;
    }
    if (a[r] < a[m])
    {
        Company t = a[m];
        a[m] = a[r];
        a[r] = t;
    }
    Company p = a[m];
    int i = l;
    int j = r;
    while (i <= j)
    {
        while (a[i] < p)
        {
            i++;
        }
        while (p < a[j])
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
    if (l < j) quickSort(a, l, j);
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
    for (int i = 0; i < n; i++)
    {
        cin >> companies[i].work;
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