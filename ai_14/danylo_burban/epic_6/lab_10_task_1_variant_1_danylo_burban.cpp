    #include <iostream>
    #include <limits>
    using namespace std;
    struct Node
    {
        int data;
        Node *next;
    };
    void create(Node *&head);
    void terminateElement(Node *&head, int index);
    void print(Node *head);
    void push(Node *&head, int index, int data);
    void terminateList(Node *&head);

    int main()
    {
        Node *head = nullptr;

        while (true)
        {
            cout << "1|    Створити список\t|\n"
                << "2|    Вивести список\t|\n"
                << "3|    Додати елемент\t|\n"
                << "4|    Знищити елемент\t|\n"
                << "5|    Знищити список\t|\n"
                << "0|    Вихід\t\t|\n";
            int choice;
            cout << "Виберіть опцію меню: ";
            while (!(cin >> choice) || choice < 0 || choice > 5)
            {
                cout << "Виберіть опцію меню: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice)
            {
            case 1:
                create(head);
                break;
            case 2:
                print(head);
                break;
            case 3:
                int index_p;
                cout << "Введіть індекс елемента для додавання: ";
                while (!(cin >> index_p) || index_p < 0)
                {
                    cout << "Введіть індекс елемента для додавання: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                int data;
                cout << "Введіть дані елемента для додавання: ";
                while (!(cin >> data))
                {
                    cout << "Введіть дані елемента для додавання: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                push(head, index_p, data);
                break;
            case 4:
                int index_t;
                cout << "Введіть індекс елемента для видалення: ";
                while (!(cin >> index_t) || index_t < 0)
                {
                    cout << "Введіть індекс елемента для видалення: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                terminateElement(head,index_t);
                break;
            case 5:
                terminateList(head);
                break;
            case 0:
                return 1;
                break;
            default:
                break;
            }
        }
    }

    void create(Node *&head)
    {
        terminateList(head);
        int n;

        cout << "Кількість елементів в початковому списку: ";
        while (!(cin >> n) || n < 0)
        {
            cout << "Кількість елементів в початковому списку: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int x;
        int *data_arr = new int[n];
        for (int i = 0; i < n; i++)
        {
            cout << "введіть елемент списку з індексом " << i << " : ";
            while (!(cin >> x))
            {
                cout << "введіть елемент списку з індексом " << i << " : ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            data_arr[i] = x;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (n == 0)
        {
            cout << "Створено пустий список";
            head = nullptr;
            delete[] data_arr;
            return;
        }
        head = new Node{data_arr[0], nullptr};
        Node *current = head;
        for (int i = 1; i < n; i++)
        {
            current->next = new Node{data_arr[i], nullptr};
            current = current->next;
        }
        delete[] data_arr;
    }
    void terminateElement(Node *&head, int index)
    {
        Node *current = head;
        int iterator = 0;
        if (head == nullptr)
        {
            return;
        }else if(index==0){
            Node *temp;
            temp=head;
            head=head->next;
            delete temp;
        }
        else
        {
            do
            {
                if (iterator+1 == index)
                {
                    Node *temp = current->next;
                    current->next = current->next->next;
                    delete temp;
                    return;
                }
                iterator++;
                current = current->next;
            } while (current->next != nullptr);
        }
    }
    void push(Node *&head, int index, int data)
    {
        Node *current = head;
        int iterator = 0;
        bool hasChanged = false;
        if (head == nullptr)
        {
            hasChanged = true;
            head = new Node{data, nullptr};
        }else if(index==0){
            Node *temp=new Node{data,nullptr};
            temp->next=head;
            head=temp;
            hasChanged = true;
        }
        else
        {
            do
            {
                if (iterator + 1 == index)
                {
                    Node *temp = new Node{data, current->next};
                    current->next = temp;
                    hasChanged = true;
                    return;
                }
                iterator++;
                current = current->next;
            } while (current != nullptr);
        }

        if (hasChanged == false)
        {
            cout << "Не вдалось додати елемент( \n";
            return;
        }
    }

    void print(Node *head)
    {
        if (head == nullptr)
        {
            cout << "Cписок порожній(\n";
            return;
        }
        Node *current = head;
        while (current != nullptr)
        {
            cout << current->data<<"|";
            current = current->next;
        }
        cout << endl;
    }
    void terminateList(Node *&head){
        while (head!=nullptr)
        {
            Node*temp;
            temp=head;
            head=head->next;
            delete temp;
        }
        
    }
