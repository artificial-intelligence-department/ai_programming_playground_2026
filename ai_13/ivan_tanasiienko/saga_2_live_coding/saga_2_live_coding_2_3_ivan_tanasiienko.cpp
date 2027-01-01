#include<cstdio>
#include<cstring>
// if capital 'a' + (c-'A')

/*
Вимоги до реалізації
Прізвища та імена зберігайте в динамічних масивах рядків (char**), для кожного рядка виділяйте пам'ять окремо (new) і звільніть її в кінці програми.
Приведення регістру винесіть в окрему функцію. Тип string не використовуйте.
Ввід виконайте функцією scanf, а вивід функцією printf.
*/

bool in(char** arr, char str[], int len)
{
    for(int i = 0; i < len; i++)
        if(strcmp(arr[i], str) == 0)
            return true;
    return false;
}

int main()
{
    int len;
    printf("Enter amount of names: ");
    scanf("%i", &len);
    if(len < 1 || len > 100)
    {
        printf("Allowed length is 1-100\n");
        return 1;
    }

    char** names = new char*[len];
    char** secondNames = new char*[100];
    char** uniques = new char*[100];
    for(int i = 0; i < len; i++) *(names + i) = new char[128];
    for(int i = 0; i < 100; i++) *(uniques + i) = new char[128];
    for(int i = 0; i < 100; i++) *(secondNames + i) = new char[128];

    for(int i = 0; i < len; i++)
    {
        char first[64];
        char second[64];
        printf("(name surname) #%d: ", i+1);
        scanf("%s", first);
        if(strlen(first) > 20)
        {
            printf("The name is too long\n");
            return 1;
        }
        for(int j = 0; first[j] != '\0'; j++)
        {
            if(!(first[j] >= 'a' && first[j] <= 'z') && !(first[j] >= 'A' && first[j] <= 'Z'))
            {
                // Sorry for my bed England
                printf("Only latin symbols are allowed\n");
                return 1;
            }
        }
        scanf("%s", second);
        if(strlen(second) > 20)
        {
            printf("The surname is too long\n");
            return 1;
        }
        for(int j = 0; second[j] != '\0'; j++)
        {
            if(!(second[j] >= 'a' && second[j] <= 'z') && !(second[j] >= 'A' && second[j] <= 'Z'))
            {
                // Sorry for my bed England x2
                printf("Only latin symbols are allowed\n");
                return 1;
            }
        }
        if(!(second[0] >= 'A' && second[0] <= 'Z')) second[0] = 'A' + (second[0] - 'a');
        if(!(first[0] >= 'A' && first[0] <= 'Z')) first[0] = 'A' + (first[0] - 'a');
        for(int j = 1; second[j] != '\0'; j++)
            if(!(second[j] >= 'a' && second[j] <= 'z')) second[j] = 'a' + (second[j] - 'A');
        
        for(int j = 0; j < strlen(second); j++) names[i][j] = second[j];
        names[i][strlen(second)] = ' ';
        names[i][strlen(second)+1] = first[0];
        names[i][strlen(second)+2] = '.';
        names[i][strlen(second)+3] = '\0';
        strcpy(secondNames[i], second);
    }
    // Well, it was fast
    for(int i = 0; i < len; i++) printf("%s\n", names[i]);
    int uniquesAm = 0;
    for(int i = 0; i < len; i++)
    {
        if(!in(uniques, secondNames[i], uniquesAm))
        { 
            strcpy(uniques[uniquesAm], secondNames[i]);
            uniquesAm++;
        }
    }
    
    printf("%d\n", uniquesAm);
    for(int i = 0; i < len; i++) delete[] names[i];
    for(int i = 0; i < 100; i++) delete[] uniques[i];
    for(int i = 0; i < 100; i++) delete[] secondNames[i];
    delete[] uniques;
    delete[] secondNames;
    delete[] names;
    return 0;
}
// Here comes the sun