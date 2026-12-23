#include<iostream>
#include <cstring>
using namespace std;
enum Genre {FIC, SCI, KID};
    struct Book {
        char title[21];
        Genre g;
        double rate;
    };
    struct Shop {
        Book* books = new Book[1];
        int capacity = 1;
        int count = 0;
    };
    void ConvertGenre (char* genre, Book& book) {
        if (strcmp(genre, "SCI")==0) {
            book.g = SCI;
        }
        else if (strcmp(genre, "FIC")==0) {
            book.g = FIC;
        } 
        else if (strcmp(genre, "KID")==0) {
            book.g = KID;
        } 
    }
    void addBook (Shop& sh, char* title, char* genre, int rating) {
        Book b;
        strcpy(b.title, title);
        ConvertGenre(genre, b);
        b.rate=rating;
        if(sh.count<sh.capacity) {
            sh.books[sh.count++] = b;
            return;
        } else {
            Book* tmp = new Book[sh.capacity*2];
            for (int i =0; i<sh.capacity; i++) {
                tmp[i] = sh.books[i];
            }
            delete[] sh.books;
            sh.books = tmp;
            sh.capacity*=2;
            sh.books[sh.count++] = b;
            return;

        }
    }
    int countGenre (Shop& sh, char* genre) {
        int c = 0;
        int type= 0;
        if(strcmp(genre, "FIC")==0) type =0;
        if(strcmp(genre, "SCI")==0) type =1;
        if(strcmp(genre, "KID")==0) type =2;
        for(int i =0; i<sh.capacity; i++) {
            if(sh.books[i].g==type) {
                c++;
            }
        }
        return c;
    }
    double avgGenre (Shop& sh, char* genre) {
        int c = 0;
        double sum =0;
        int type= 0;
        if(strcmp(genre, "FIC")==0) type =0;
        if(strcmp(genre, "SCI")==0) type =1;
        if(strcmp(genre, "KID")==0) type =2;
        for(int i =0; i<sh.capacity; i++) {
            if(sh.books[i].g==type) {
                c++;
                sum+=sh.books[i].rate;
            }
        }
        return sum/c;
    }
    char* bestGenre (Shop& sh, char* genre) {
        int c = 0;
        int curr_max=0;
        int type= 0;
        char* max_title = new char[21];
        if(strcmp(genre, "FIC")==0) type =0;
        if(strcmp(genre, "SCI")==0) type =1;
        if(strcmp(genre, "KID")==0) type =2;
        for(int i =0; i<sh.capacity; i++) {
            if(sh.books[i].g==type) {
                if(sh.books[i].rate>curr_max) {
                    curr_max=sh.books[i].rate;
                    strcpy(max_title, sh.books[i].title);
                }
            }
        }
        if (c==0) {
            strcpy(max_title, "NONE");
        }
        return max_title;
    }
int main() {
    int n;
    scanf("%d", &n);
    Shop S;
    for (int i =0; i<n; i++) {
        char command[21];
        scanf("%21s", command);
        if (strcmp(command, "ADD")==0) {
            char title[21];
            scanf("%21s", title);
            char genre[4];
            scanf("%21s", genre);
            int rating;
            scanf("%u", &rating);
            addBook(S, title, genre, rating);
        }
        if (strcmp(command, "COUNT")==0) {
            char genre[4];
            scanf("%21s", genre);
            printf("%d\n", countGenre(S, genre));
        }
        if (strcmp(command, "AVG")==0) {
            char genre[4];
            scanf("%21s", genre);
            printf("%.2f\n", avgGenre(S, genre));
        }
        if (strcmp(command, "BEST")==0) {
            char genre[4];
            scanf("%21s", genre);
            printf("%s\n", bestGenre(S, genre));
        }
        
    }
}