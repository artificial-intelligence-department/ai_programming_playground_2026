#include <cstring>
#include <cstdio>

using namespace std;

enum Genre {
    genre_fic,
    genre_sci,
    genre_kid,
};

struct Book {
    char title[21];
    Genre genre;
    int rating;
};

struct Shop {
    Book books[1001];
    int count = 0;
};

Genre WhichGenre(char* s){
    Genre genre;
    if (strcmp(s, "FIC") == 0) genre = genre_fic;
    if (strcmp(s, "SCI") == 0) genre = genre_sci;
    if (strcmp(s, "KID") == 0) genre = genre_kid;
    return genre;
}

int main(){
    int n;
    scanf("%d", &n);

    Shop shop;
    char cmd[7];

    for (int i = 0; i < n; i++) {
        scanf("%6s", cmd);

        if (strcmp(cmd, "ADD") == 0){
            char name[21] = {};
            char genre[4] = {};
            int rate = 0;
            scanf("%20s %3s %d", name, genre, &rate);

            strcpy(shop.books[shop.count].title, name);
            shop.books[shop.count].genre = WhichGenre(genre);
            shop.books[shop.count].rating = rate;
            shop.count++;
        }
        if (strcmp(cmd, "COUNT") == 0){
            char genre[4] = {};
            scanf("%s", genre);
            int count = 0;
            for (int i = 0; i < shop.count; i++){
                if (shop.books[i].genre == WhichGenre(genre)) count++;
            }
            printf("%d\n", count);
        }
        if (strcmp(cmd, "AVG") == 0){
            char genre[4] = {};
            scanf("%s", genre);
            int count = 0;
            int sum = 0;
            for (int i = 0; i < shop.count; i++){
                if (shop.books[i].genre == WhichGenre(genre)) {
                    count++;
                    sum += shop.books[i].rating;
                }
            }
            if (sum == 0) printf("0.00\n");

            else printf("%.2f\n", float(sum)/count);  
        }
        if (strcmp(cmd, "BEST") == 0){
            char genre[4] = {};
            scanf("%s", genre);
            int best = -1;
            int bestidx = 0;
            for (int i = 0; i < shop.count; i++){
                if (shop.books[i].genre == WhichGenre(genre) && shop.books[i].rating>best){
                    best = shop.books[i].rating;
                    bestidx = i;
                };
            }
            if (best == -1){
                printf("NONE\n");
            }
            else {
                printf("%s\n", shop.books[bestidx].title);
            }
        }
    }

    return 0;
}