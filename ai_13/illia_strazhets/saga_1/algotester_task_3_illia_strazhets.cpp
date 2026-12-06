// Algotester, NULP ICPC Practice 6 (S3) - beginners, задача C «Шифрування корупційних схем»
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <string>
using namespace std;
int main()
{
    string s;
    string result;
    cin >> s;
    int count = 1;
    // Критерій «цикл for»: проходимо всі символи рядка, i доходить до s.length(), щоб дописати останню групу однакових символів
    for (int i = 1; i <= s.length(); i++)
    {
        if (i < s.length() && s[i] == s[i - 1])
        {
            count++;
        }
        else
        {
            result += to_string(count) + s[i - 1];
            count = 1;
        }
    }
    cout << result;
    return 0;
}