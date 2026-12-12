#include <iostream>
using namespace std;

void mergeSort(long long *arr, long long *tmp, int l, int r)
{
    if (r - l < 1)
        return;
    int mid = l + (r - l) / 2;
    mergeSort(arr, tmp, l, mid);
    mergeSort(arr, tmp, mid + 1, r);

    int i = l, j = mid + 1, t = l;
    while (i <= mid && j <= r)
    {
        if (arr[i] <= arr[j])
            tmp[t++] = arr[i++];
        else
            tmp[t++] = arr[j++];
    }
    while (i <= mid)
        tmp[t++] = arr[i++];
    while (j <= r)
        tmp[t++] = arr[j++];
    for (int p = l; p <= r; p++)
        arr[p] = tmp[p];
}

int main()
{


    int n, m;
    cin >> n;
    long long *a = new long long[n];
    for (int i = 0; i < n; i++)
        cin >> a[i];
    cin >> m;
    long long *b = new long long[m];
    for (int i = 0; i < m; i++)
        cin >> b[i];
    long long k;
    cin >> k;

    int size = n > m ? n : m;
    long long *tmp = new long long[size];
    mergeSort(a, tmp, 0, n - 1);
    mergeSort(b, tmp, 0, m - 1);

    long long lo = -2000000000LL, hi = 2000000000LL;
    while (true)
    {
        // [Критерій 11] break завершує бінарний пошук, коли межі зійшлися, а continue одразу переходить до наступної ітерації, коли mid уже підходить
        if (lo >= hi)
            break;
        long long mid = lo + (hi - lo) / 2;

        long long cnt = 0;
        int j = m - 1;
        for (int i = 0; i < n; i++)
        {
            while (j >= 0 && a[i] + b[j] > mid)
                j--;
            cnt += j + 1;
        }

        if (cnt >= k)
        {
            hi = mid;
            continue;
        }
        lo = mid + 1;
    }

    cout << lo << endl;

    delete[] a;
    delete[] b;
    delete[] tmp;
    return 0;
}