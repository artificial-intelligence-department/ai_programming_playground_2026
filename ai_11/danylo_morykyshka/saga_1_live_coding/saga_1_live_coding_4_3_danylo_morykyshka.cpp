#include <iostream>

using namespace std;

struct Store
{
    char name[20];
    int* prices;
};
int main()
{
    Store st;
    int s, p;
    cin >> s >> p;
    int count= 0;
    int* sumsOfArr = new int[s];
    while (s > 0)
    {
        cin >> st.name;
        int* prices = st.prices;
        for (int i = 0; i < p; i++)
        {
            cin >> *(prices + i);
            sumsOfArr[count] += *(prices + i);
            count++;
        }
        s--;
    }
    cout << sumsOfArr[count] << endl;
    
}