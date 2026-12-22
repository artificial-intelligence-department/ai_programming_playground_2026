/*
  	lab 6 v1
  	Соколовський Дмитро
  	ШІ-12
*/
#include <cstring>
#include <cstdio>

using namespace std;

int main()
{
    char s[256] , longS[256] = "" , shortS[256] = "";
    printf("Введіть рядок: ");

    fgets(s , sizeof(s) , stdin);
    char* word = strtok(s, " .\n");
    strcpy(longS, word);
    strcpy(shortS, word);

    while (word != NULL)
    {
        if(strlen(word) > strlen(longS))
        {
            strcpy(longS , word);
        }
        if(strlen(word) < strlen(shortS))
        {
            strcpy(shortS , word);
        }
        word = strtok(NULL, " .\n");
    }

    printf("Найдовше слово: %s\n" , longS);
    printf("Найкоротше слово: %s\n" , shortS);
    return 0;
}