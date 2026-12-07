#include <iostream>

using namespace std;

const int MAX_N = 100000;

int owner[2 * MAX_N + 1];

// Критерій: вказівник на масив, у який функція записує власника кожної карти
void readCards(int* cardOwner, int n, int player)
{
    for (int i = 0; i < n; i++)
    {
        int card;
        cin >> card;
        if (card >= 1 && card <= 2 * n)
        {
            *(cardOwner + card) = player;
        }
    }
}

int main()
{
    int n;
    cin >> n;
    if (cin.fail() || n < 1 || n > MAX_N)
    {
        cout << "Error: invalid n" << endl;
        return 1;
    }

    readCards(owner, n, 1);
    readCards(owner, n, 2);

    int wins = 0;
    int opponentCardsBelow = 0;
    for (int card = 1; card <= 2 * n; card++)
    {
        if (owner[card] == 2)
        {
            opponentCardsBelow++;
        }
        else if (owner[card] == 1 && opponentCardsBelow > 0)
        {
            wins++;
            opponentCardsBelow--;
        }
    }

    if (wins > n / 2)
    {
        cout << "Possible" << endl;
    }
    else
    {
        cout << "Impossible" << endl;
    }
    return 0;
}
