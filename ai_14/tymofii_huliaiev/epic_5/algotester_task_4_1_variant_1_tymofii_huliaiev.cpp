#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;









int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    int m;
    cin >> m;
    vector<int> b(m);
    for(int j = 0; j < m; j++)
    {
        cin >> b[j];
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
        
    // Різниця N-M
    vector<int> nMm;
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(nMm));
    cout << nMm.size() << "\n";
    for (int i = 0; i < nMm.size(); i++) 
    {
    cout << nMm[i] << " "; 
    }
    cout << "\n";

    // Різниця M-N
    vector<int> mMn;
    set_difference(b.begin(), b.end(), a.begin(), a.end(), back_inserter(mMn));
    cout << mMn.size() << "\n";
    for (int i = 0; i < mMn.size(); i++) 
    {
    cout << mMn[i] << " "; 
    }
    cout << "\n";
    
    // Перетин
    vector<int> nIm;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), back_inserter(nIm));
    cout << nIm.size() << "\n";
    for (int i = 0; i < nIm.size(); i++) 
    {
    cout << nIm[i] << " "; 
    }
    cout << "\n";

    // Об'єднання
    vector<int> nUm;
    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(nUm));
    cout << nUm.size() << "\n";
    for (int i = 0; i < nUm.size(); i++) 
    {
    cout << nUm[i] << " "; 
    }
    cout << "\n";

    // Симетрична різниця
    vector<int> nSm;
    set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(nSm));
    cout << nSm.size() << "\n";
    for (int i = 0; i < nSm.size(); i++) 
    {
    cout << nSm[i] << " "; 
    }
    cout << "\n";



}