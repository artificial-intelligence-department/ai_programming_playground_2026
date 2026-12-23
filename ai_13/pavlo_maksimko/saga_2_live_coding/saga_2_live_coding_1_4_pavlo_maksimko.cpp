#include <iostream>
#include <cstring>

using namespace std;

const int SYMB = 21;
const int N_MAX = 1000;
const int MAX = 100;
const int MIN = 1;

enum class Type{ REGULAR = 1, URGENT };

struct Prescription {
    char name[SYMB];
    int count;
};

istream &operator>>(istream &is, Prescription p)
{
    return is >> p.name >> p.count;
}

ostream &operator<<(ostream &os, Prescription p)
{
    return os << p.name << " " << p.count;
}

struct Dequeue {
    Prescription presriptions[2 * N_MAX];
    int first_urg = 0;
    int last_urg = 0;
    int first = N_MAX - 1;
    int last = N_MAX - 1;

    void push(Prescription x, Type type)
    {
        if(type == Type::URGENT) 
        {
            presriptions[last_urg] = x;
            last_urg++;
        }
        else
        {
            presriptions[last] = x;
            last++;
        }
    }

    bool pop(Prescription &x)
    {
        if(first_urg == last_urg)
        {
            if(first == last) return false;
            else 
            {
                x = presriptions[first];
                first++;
            }
        }
        else
        {
            x = presriptions[first_urg];
            first_urg++;
        }
        return true;
    }

    bool empty()
    {
        return (first_urg == last_urg) && (first == last);
    }

    void print()
    {
        if(empty())
        {
            cout << "EMPTY" << endl;
        }
        else 
        {
            for(int i = first_urg; i < last_urg; i++) cout << presriptions[i] << endl;
            for(int i = first; i < last; i++) cout << presriptions[i] << endl;
        }
    }
};

struct Pharmacy {
    Dequeue queue;
    int count_given = 0;
};

bool validInt(int &value, int max, int min);

int main()
{
    int n;   
    if(!validInt(n, N_MAX, MIN))
    {
        cout << "Некоректно введені дані!" << endl;
        return 1;
    }
    for(int i = 0; i < n; i++)
    {
        Pharmacy phar;
        char command[SYMB];
        cin >> command;
        if(strcmp(command, "ADD") == 0)
        {
            Prescription p;
            cin >> p;
            Type type = Type::REGULAR;
            phar.queue.push(p, type);
        }
        else if(strcmp(command, "URGENT") == 0)
        {
            Prescription p;
            cin >> p;
            Type type = Type::URGENT;
            phar.queue.push(p, type);
        }
        else if(strcmp(command, "GIVE") == 0)
        {
            Prescription p;
            phar.queue.pop(p);
            phar.count_given++;
            cout << p << endl;
        }
        else if(strcmp(command, "STAT") == 0)
        {
            cout << phar.count_given << " " << (phar.queue.last_urg - phar.queue.first_urg) + (phar.queue.last - phar.queue.first) << endl;
        }
        else 
        {
            phar.queue.print();
        }
    }
    return 0;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    cin >> m;
    if(cin.fail() || (cin.eof() && !isspace(cin.peek()))) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}