#include <iostream>
#include <cstring>
using namespace std;
enum Genre{
    FIC,
    SCI,
    KID
};
struct Book{
    char title[21];
    Genre genre;
    float rating;
};
struct Shop
{
    Book book;
    Shop* next;
};
void ADD(Shop*&head, char* title,Genre genre, float rating){
    Shop *newElement=new Shop;
    strcpy(newElement->book.title,title);
    newElement->book.genre=genre;
    newElement->book.rating=rating;
    newElement->next=nullptr;
    if(head==nullptr){
        head=newElement;
        return;
    }
    Shop* current=head;
    while(current->next!=nullptr){
        current=current->next;
    }
    current->next=newElement;
}
int COUNT(Shop*head, Genre genre){
    int counter=0;
    if(head==nullptr){
        return 0;
    }
    Shop* current=head;
    while (true)
    {
         if(current->book.genre==genre){
            counter++;
        }
        if(current->next!=nullptr){
            current=current->next;
        }else{
            break;
        }
        
    }
    
    return counter;    
}
float AVG(Shop*head, Genre genre){
    int counter=0;
    float rating =0;
    if(head==nullptr){
        return 0.00;
    }
    Shop* current=head;
    
    while (true)
    {
         if(current->book.genre==genre){
            counter++;
            rating+=current->book.rating;
        }
        if(current->next!=nullptr){
            current=current->next;
        }else{
            break;
        }
        
    }
    return rating/counter;    
}
void Best(Shop*head,Genre genre){
    int best=0;
    char title[21];
    if(head==nullptr){
        cout<<"NONE";
        return;
    }
    Shop* current=head;
    
    while (true)
    {
         if(current->book.genre==genre){
            if(best<current->book.rating){
                best=current->book.rating;
                strcpy(title,current->book.title);
            }
        }
        if(current->next!=nullptr){
            current=current->next;
        }else{
            break;
        }
        
    }
    cout<<title;    
}
int main(){
    Shop* head=nullptr;
    char title1[5]={"1986"};
    char title2[5]={"1986"};
    ADD(head,title1,SCI,5.0);
    ADD(head,title2,SCI,5.0);
    ADD(head,title1,SCI,6.00);
    //функції працюють залишилось реалізуввати ввід саме від користувача який буде їх використовувати (звірятимемо переш слово з набором доступних команд і прийматимемо наступні данні в залежності уже від самої команди якщо наприклад ADD то далі будемо очікувати ще 3 строкові данні якщо ж COUNT то тільки одну)
    cout<<COUNT(head,SCI);
    return 0;
}