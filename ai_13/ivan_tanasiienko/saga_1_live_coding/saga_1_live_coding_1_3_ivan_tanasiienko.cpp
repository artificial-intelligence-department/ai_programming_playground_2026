#include<cstdio>
#include<cstring>
/*
Вхідні дані
У першому рядку задано два цілих числа n та m: кількість полиць і кількість місць на полиці.
У кожному з наступних n рядків задано по m символів X або . без пропусків.
Вихідні дані
Виведіть n рядків. У кожному рядку виведіть через пропуск два числа: 
кількість вільних місць на полиці 
та довжину найдовшої групи вільних місць підряд.
Далі виведіть відсоток зайнятих місць від усіх місць вітрини з двома знаками після коми.
В останньому рядку виведіть номер полиці (з 1) з найдовшою групою вільних місць. Якщо таких полиць кілька, 
виведіть першу, а якщо вільних місць немає взагалі, виведіть 0.
Обмеження
1 ≤ n, m ≤ 100.
Вимоги до реалізації
Схему зберігайте в динамічному двовимірному масиві: пам'ять виділяється за розмірами n та m (new) і 
звільняється в кінці програми (delete[]).
Аналіз однієї полиці винесіть в окрему функцію, яка отримує рядок через вказівник, а обидва результати 
повертає через посилання.
Ввід виконайте функцією scanf, а вивід функцією printf.

*/
void analyse(char* arr, int& free, int& longest, int& sum)
{
    free = 0;
    longest = 0;
    int streak = 0;
    for(int i = 0; arr[i] != '\0'; i++)
    {
        if(arr[i] == '.') free++;
    }
    for(int i = 0; arr[i] != '\0'; i++)
    {
        if(arr[i] == '.')
        {
            streak++;
        }
        else
        {
            if(streak > longest) longest = streak;
            streak = 0;
        }
    }
    if(streak > longest) longest = streak;
    sum += free;
}

int main()
{
    // 1 ≤ n, m ≤ 100.
    int h, w;
    
    if(!scanf("%d %d", &h, &w) || (h < 1 || h > 100) || (w < 1 || w > 100))
    {
        printf("Введено хибні значення\n");
        return 1;
    }
    char** arr = new char*[h]; // Ohhhhhhh....... here we go... now validation speedrun and at least one single task is done
    for(int i = 0; i < h; i++) arr[i] = new char[w];
    for(int i = 0; i < h; i++)
    {
        scanf("%s", *(arr + i));
        // Unfinished validation
        // for(int j = 0; **(arr+i) != '\0'; j++)
        // {
        //     if(**(arr+i) != '.' || **(arr+i) != 'X')
        //     {
        //         printf("Введено хибні значення\n");
        //         for(int k = 0; k < h; k++) delete[] arr[k];
        //         delete[] arr;
        //         return 1;
        //     }
        // }
    }

    int free, longest;
    int* longests = new int[h];
    int sum = 0;
    int max = 0;
    int maxid;
    for(int i = 0; i < h; i++)
    {
        analyse(*(arr + i), free, longest, sum);
        printf("%d %d\n", free, longest);
        longests[i] = longest;
        if(sum > max)
        {
            max = sum;
            maxid = i + 1;
        }
    }
    printf("%.2f\n", ((double(w*h) - sum) * 100)/(w*h));
    printf("%d\n", maxid);
    for(int i = 0; i < h; i++) delete[] arr[i];
    delete[] longests;
    delete[] arr;
    return 0;
}