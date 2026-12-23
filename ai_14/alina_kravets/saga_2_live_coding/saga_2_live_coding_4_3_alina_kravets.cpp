#include <cstdio>
#include <cstring>
#include <cctype>

bool validText(char text[])
{
    bool valid = true;
    if (strlen(text) < 1 || strlen(text) > 1000) valid = false;
    for (int i = 0; i < strlen(text); i++)
    {
        if (!isalpha(text[i])) valid = false;
    }
    return valid;
}

char* smallerText (char text[])
{
    int n = 1;
    for (int i = 0; i < strlen(text) - 1; i++)
    {
        if (text[i] != text[i+1]) n++;
    }
    char* small = new char[n*2 + 1];
    int index = 0;
    int count = 1;
    for (int i = 0; i < strlen(text) - 1; i++)
    {
        if (text[i] != text[i + 1])
        {
            small[index] = text[i];
            small[index + 1] = count;
            count = 1;
            index += 2;
        }
        else count++;
        if (i + 1 == strlen(text) - 1)
        {
            small[index] = text[i + 1];
            small[index + 1] = count;
            count = 1;
            index += 2;
        }
    }
    return small;
}

int main()
{
    char text[1001] = {'\0'};
    scanf("%s", text);
    if (!validText(text))
    {
        printf("Wrong input\n");
        return 1;
    }

    char *code = new char[strlen(text) + 1];
    for (int i = 0; i < strlen(text); i++)
    {
        code[i] = text[i];
    }
    code[strlen(text) + 1] = '\0';

    char *small = smallerText(code);

    for (int i = 0; i < strlen(small); i++)
    {
        if (i%2 == 0) printf("%c", small[i]);
        else printf("%d", small[i]);
    }
    printf("\n");

    int max = 1;
    for (int i = 1; i < strlen(small); i += 2)
    {
        if (small[i] > small[max]) max = i;
    }
    printf("%c %d\n", small[max - 1], small[max]);

    if (strlen(small) < strlen(code)) printf("YES\n");
    else printf("NO\n");

    delete[] code;
    code = nullptr;
    delete[] small;
    small = nullptr;

    return 0;
}