#include <iostream>
#include <cstring>

using namespace std;

enum class Genre { FIC = 1, SCI = 2, KID = 3, UNKNOWN = 4 };

struct Book {
    char title[25];
    Genre genre;
    double rating;
};

struct Shop {
    Book array[1000] = {};
    int quantity = 0;
};

Genre parseGenre(char *c) {
    if (strcmp(c, "FIC") == 0) return Genre::FIC;
    if (strcmp(c, "SCI") == 0) return Genre::SCI;
    if (strcmp(c, "KID") == 0) return Genre::KID;
    cout << "Помилка введення жанру" << endl;
    return Genre::UNKNOWN;
}

int main() {
    int n;
    Shop shop;
    while (!(cin >> n) || n < 1 || n > 1000) {
        cout << "Помилка введення даних" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    for (int i = 0; i < n; i++) {
        char command[5] = "";
        while (!(cin >> command) || strlen(command) > 25  || strlen(command) < 1) {
            cout << "Помилка введення даних" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
        if (strcmp(command, "ADD") == 0) {
            Book *book;
            char genre[5] = "";
            char title[25] = "";
            while (!(cin >> title) || strlen(title) > 25 || strlen(title) < 1) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            strcmp(book->title, title);

            while (!(cin >> genre) || strlen(genre) > 5 || strlen(genre) < 1) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }

            Genre temp = parseGenre(genre);
            book->genre = temp;

            while (!(cin >> book->rating) || book->rating > 10.0 || book->rating < 0.0) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }

            shop.array[shop.quantity] = *book;
            shop.quantity++;

        } else if (strcmp(command, "COUNT") == 0) {
            char genre[5];
            while (!(cin >> genre) || strlen(genre) > 5 || strlen(genre) < 1) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            int count = 0;
            for (int i = 0; i < shop.quantity; i++) {
                if (shop.array[i].genre == parseGenre(genre)) {
                    count++;
                }
            }
            cout << count << endl;
        } else if (strcmp(command, "AVG") == 0) {
            double sum = 0;
            int amount = 0;
            char genre[5];

            while (!(cin >> genre) || strlen(genre) > 5 || strlen(genre) < 1) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            for (int i = 0; i < shop.quantity; i++) {
                if (shop.array[i].genre == parseGenre(genre)) {
                    sum += shop.array[i].rating;
                    amount++;
                }
            }
            cout << (amount == 0 ? 0.00 : (sum / amount)) << endl;
        }  else if (strcmp(command, "BEST") == 0) {
            char genre[5];

            while (!(cin >> genre) || strlen(genre) > 5 || strlen(genre) < 1) {
                cout << "Помилка введення даних" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            Book best;
            int max_rating = -1; // then none
            for (int i = 0; i < shop.quantity; i++) {
                if (shop.array[i].genre == parseGenre(genre)) {
                    if (shop.array[i].rating > max_rating) {
                        max_rating = shop.array[i].rating;
                        best = shop.array[i];
                    }
                }
            }
            if (max_rating == -1) {
                cout << "NONE" << endl;
            } else {
                cout << best.title;
            }
        }
    }

    return 0;
}