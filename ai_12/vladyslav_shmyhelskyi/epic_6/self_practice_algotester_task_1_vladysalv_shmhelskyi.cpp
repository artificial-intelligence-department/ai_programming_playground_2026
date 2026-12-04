
#include <iostream>
using namespace std;

int main()
{
    int N;
    cin >> N;

    int A[2000], C[2000], best[2000];

    for (int i = 0; i < N; i++)
        cin >> A[i];

    long long B;
    cin >> B;

    for (int i = 0; i < N; i++)
    {   
        cin >> C[i];
        best[i] = C[i];
    }

    long long answer = 0;

    for (int i = 0; i < N; i++)
        answer += (long long)A[i] * C[i];

    for (int k = 1; k < N; k++)
    {   
        long long total = B * k;

        for (int i = 0; i < N; i++)
        {
            int basket = (i + k) % N;

            if (C[basket] < best[i])
                best[i] = C[basket];

            total += (long long)A[i] * best[i];
        }

        if (total < answer)
            answer = total;
    }

    cout << answer << endl;

    return 0;
}
