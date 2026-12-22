/*
    Кумедні паролі 0533
  	Соколовський Дмитро
  	ШІ-12
*/

#include <cstdio>
#include <cstring>

using namespace std;

int main()
{
    char username[11];
    scanf("%10s" , username);
    int left = 0;
    int right = strlen(username) - 1;

    while(left <= right)
    {
        printf("%c" , username[left]);
        if(left != right)
        {
            printf("%c" , username[right]);
        }
        left++;
        right--;
    }
    printf("\n");
    
    return 0;
}