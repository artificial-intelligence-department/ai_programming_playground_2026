#include <iostream>
using namespace std;

struct Node {
    int value; 
    Node* next;
};

int candies[100005];

int main() {
    int candyCount;
    cin >> candyCount;

    int sevensCount = 0;
    for (int i = 0; i < candyCount; i++) {
        cin >> candies[i];
        if (candies[i] == 7) {
            sevensCount++;
        }
    }

    long long totalHappiness = 0; 

    if (sevensCount == 0) {
        totalHappiness = 8 * (candyCount - 2);
        cout << totalHappiness;
        return 0;
    }

    Node* topNode = new Node; // перша цукерка(їсти не можна)
    topNode->value = candies[0];
    topNode->next = NULL;
    int stackSize = 1;

    for (int i = 1; i < candyCount; i++) {
        int currentCandy = candies[i];

        if (currentCandy == 7) {
            while (topNode->value == 4 && topNode->next != NULL) {
                totalHappiness += topNode->next->value + 7;

                Node* removedNode = topNode;
                topNode = topNode->next;
                delete removedNode;
                stackSize--;
            }

            Node* newNode = new Node;
            newNode->value = 7;
            newNode->next = topNode;
            topNode = newNode;
            stackSize++;
        } 
        else {
            if (i < candyCount - 1 && topNode->value == 7) {
                totalHappiness += 7 + candies[i + 1];
            } else {
                Node* newNode = new Node;
                newNode->value = 4;
                newNode->next = topNode;
                topNode = newNode;
                stackSize++;
            }
        }
    }

    int middleSevens = stackSize - 2;
    int firstCandy = candies[0];
    int lastCandy = candies[candyCount - 1];

    if (middleSevens == 1) {
        totalHappiness += firstCandy + lastCandy;
    } else if (middleSevens >= 2) {
        int biggerEdge = firstCandy;
        if (lastCandy > biggerEdge) {
            biggerEdge = lastCandy;
        }

        int sevensBetweenSevens = middleSevens - 2;
        totalHappiness += 14 * sevensBetweenSevens;

        totalHappiness += biggerEdge + 7;

        totalHappiness += firstCandy + lastCandy;
    }

    cout << totalHappiness;

    while (topNode != NULL) {
        Node* removedNode = topNode;
        topNode = topNode->next;
        delete removedNode;
    }

    return 0;
}