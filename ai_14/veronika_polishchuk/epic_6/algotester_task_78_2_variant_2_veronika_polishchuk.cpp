// Алготестер 78 лабораторна, варіант 2
// Поліщук Вероніка

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DynamicArray
{
private:
    T* arr;
    int Size;
    int Capacity;

    void resize(int N)
    {
        if (Size + N >= Capacity)
        {
            while (Size + N >= Capacity)
            {
                Capacity *= 2;
            }

            T* newArr = new T[Capacity];

            for (int i = 0; i < Size; i++)
            {
                newArr[i] = arr[i];
            }

            delete[] arr;
            arr = newArr;
        }
    }

public:
    // Конструктор
    DynamicArray()
    {
        Size = 0;
        Capacity = 1;
        arr = new T[Capacity];
    }

    // Деструктор
    ~DynamicArray()
    {
        delete[] arr;
    }

    // Вставка елементів
    void insert(int index, int N)
    {
        resize(N);

        for (int i = Size - 1; i >= index; i--)
        {
            arr[i + N] = arr[i];
        }

        for (int i = 0; i < N; i++)
        {
            cin >> arr[index + i];
        }

        Size += N;
    }

    // Видалення елементів
    void erase(int index, int n)
    {
        for (int i = index; i < Size - n; i++)
        {
            arr[i] = arr[i + n];
        }

        Size -= n;
    }

    // Фактичний розмір масиву
    int size() const
    {
        return Size;
    }

    // Зарезервована пам'ять
    int capacity() const
    {
        return Capacity;
    }

    // Перевантаження оператора []
    T& operator[](int index)
    {
        return arr[index];
    }

    // Перевантаження оператора <<
    friend ostream& operator<<(ostream& out, const DynamicArray<T>& obj)
    {
        for (int i = 0; i < obj.Size; i++)
        {
            out << obj.arr[i] << " ";
        }

        return out;
    }
};

int main(){
    int Q;
    cin >> Q;

    DynamicArray<int> arr;

    char command[10];

    for (int i = 0; i < Q; i++)
    {
        cin >> command;

        if (strcmp(command, "insert") == 0)
        {
            int index, N;
            cin >> index >> N;

            arr.insert(index, N);
        }
        else if (strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;

            arr.erase(index, n);
        }
        else if (strcmp(command, "size") == 0)
        {
            cout << arr.size() << '\n';
        }
        else if (strcmp(command, "capacity") == 0)
        {
            cout << arr.capacity() << '\n';
        }
        else if (strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;

            cout << arr[index] << '\n';
        }
        else if (strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;

            arr[index] = value;
        }
        else if (strcmp(command, "print") == 0)
        {
            cout << arr << '\n';
        }
    }

    return 0;
}