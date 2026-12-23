// Here we are...
#include<cstdio>
#include<cstring>
/* 
Обмеження
1 ≤ n ≤ 1000, назва має від 1 до 20 латинських літер і цифр.
Вимоги до реалізації
Жанр опишіть перелічуваним типом enum, книгу структурою Book, а склад книг структурою Shop, яка містить масив книг і їх кількість.
Переведення назви жанру з рядка в enum винесіть у функцію.
Контейнери та тип string не використовуйте: назви зберігайте в масивах char.
*/

enum Genre{FIC, SCI, KID, NONE};

// Кожна книга має назву, жанр і оцінку від 1 до 10.

Genre getGenre(char type[])
{
    Genre genre;
    strcmp(type, "FIC") == 0 ? genre = FIC : strcmp(type, "SCI") ? genre = SCI : strcmp(type, "KID") ? genre = KID : genre = NONE;
    return genre;
}

struct Book
{
    char name[21];
    Genre type;
    float rating;
};

struct Shop
{
    Book books[1000];
    int amount = 0;

    void Add(char title[], char type[], float rating)
    {
        strcpy(books[amount].name, title);
        Genre genre = getGenre(type);
        books[amount].type = genre;
        books[amount].rating = rating;
        amount++;
    }
    void Count(char type[])
    {
        Genre genre = getGenre(type);
        int res = 0;
        for(int i = 0; i < amount; i++)
            if(books[i].type == genre)
                res++;
        printf("%d\n", res);
    }
    void Average(char type[])
    {
        Genre genre = getGenre(type);
        float avg = 0;
        int am = 0;
        for(int i = 0; i < amount; i++)
            if(books[i].type == genre)
            {
                avg += books[i].rating;
                am++;
            }
        am > 0 ? printf("%.2f\n", avg/am) : printf("0.00\n");
    }
    void Best(char type[])
    {
        Genre genre = getGenre(type);
        float best = 0;
        char bestName[21];
        for(int i = 0; i < amount; i++)
            if(books[i].type == genre)
               if(books[i].rating > best)
                {
                    best = books[i].rating;
                    strcpy(bestName, books[i].name);
                }
        best != 0 ? printf("%s\n", bestName) : printf("NONE\n");
    }
};

/*
Команда ADD title genre rating додає книгу. 
Команда COUNT genre виводить кількість книг жанру. 
Команда AVG genre виводить середню оцінку жанру з двома знаками після коми, а якщо книг немає, то 0.00. 
Команда BEST genre виводить назву книги жанру з найбільшою оцінкою. 
Якщо таких книг кілька, виведіть ту, що додана раніше, а якщо книг у жанрі немає, виведіть NONE.

*/

int main()
{
    int ops;
    Shop shop;
    scanf("%d", &ops);
    if(ops < 1 || ops > 1000)
    {
        printf("Allowed amount of operations 1-1000\n");
        return 1;
    }

    for(int i = 0; i < ops; i++)
    {
        char command[8];
        scanf("%s", command);
        if(strcmp(command, "ADD") == 0)
        {
            char title[21];
            scanf("%s", title);
            if(strlen(title) > 20)
            {
                printf("Length of title can be from 1 to 20\n");
                return 1;
            }
            char genre[4];
            scanf("%s", genre);
            if(strlen(genre) != 3)
            {
                printf("Length of title can be only 3\n");
                return 1;
            }
            float rating;
            scanf("%f", &rating);
            if(rating < 1 || rating > 10)
            {
                printf("Rating can be from 1 to 10\n");
                return 1;
            }
            shop.Add(title, genre, rating);
        }
        if(strcmp(command, "COUNT") == 0)
        {
            char genre[4];
            scanf("%s", genre);
            shop.Count(genre);
        }
        if(strcmp(command, "AVG") == 0)
        {
            char genre[4];
            scanf("%s", genre);
            if(strlen(genre) != 3)
            {
                printf("Length of title can be only 3\n");
                return 1;
            }
            shop.Average(genre);
        }
        if(strcmp(command, "BEST") == 0)
        {
            char genre[4];
            scanf("%s", genre);
            if(strlen(genre) != 3)
            {
                printf("Length of title can be only 3\n");
                return 1;
            }
            shop.Best(genre);
        }
    }

    return 0;
}