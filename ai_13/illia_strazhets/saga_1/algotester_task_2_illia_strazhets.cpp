// Algotester, NULP ICPC Practice 6 (S3) - beginners, задача B «Допоможе чи заб'є?»
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <string>
using namespace std;
int main()
{
    int k = 0;
    string s;
    // Критерій «оператори введення та виведення»: cin зчитує k і повідомлення, cout виводить відповідь YES або NO
    cin >> k >> s;
    int count = 0;
    size_t pos = s.find("TOILET");
    while (pos != string::npos)
    {

        pos = s.find("TOILET", pos + 6);
        count++;
    }

    if (count >= k)
    {
        cout << "YES";
    }
    else if (count != k)
    {
        cout << "NO";
    }
    return 0;
}