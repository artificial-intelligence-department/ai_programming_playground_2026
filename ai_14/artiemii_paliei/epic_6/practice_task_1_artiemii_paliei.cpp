/*
    Сервісний центр: черга ремонтів
    Прізвище: Палєй
    Група: ШІ-14
*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

const int MAX_MASTERS = 5;
const int MASTER_NAME_LIMIT = 23;
const int CLIENT_NAME_LIMIT = 15;
int next_order_number = 101;

enum class DeviceType
{
    PHONE = 1,
    LAPTOP,
    TV
};

enum class Status
{
    WAITING,
    REPAIR,
    DONE
};

struct Money
{
    int hrn;
    int kop;
};

struct Date
{
    int day;
    int month;
    int year;
};

struct Client
{
    char name[CLIENT_NAME_LIMIT + 1] = "";
    char phone_number[11];
};

union DeviceInfo
{
    int imei;
    char serial[12];
    int inches;
};

struct Order
{
    int number;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    size_t priority;
    Money price;
    Status status;
    char master_name[MASTER_NAME_LIMIT + 1] = "";
};

struct OrderNode
{
    Order order;
    OrderNode *prev = nullptr;
    OrderNode *next = nullptr;
};

struct OrderList
{
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    size_t size = 0;
};

struct QNode
{
    Order *order;
    QNode *next = nullptr;
};

struct Master
{
    char name[MASTER_NAME_LIMIT + 1] = "";
    size_t done_repairs = 0;
    Money revenue = {0, 0};
    Master *next = nullptr;
};

enum class ActionType
{
    ADD,
    REMOVE
};

struct Action
{
    ActionType type;
    Order order_copy;
    Action *next = nullptr;
};

struct RPNNode
{
    Money value;
    bool is_integer;
    RPNNode *next = nullptr;
};

Money operator+(const Money &left, const Money &right)
{
    long long total_kopiiky = ((long long)(left.hrn) * 100 + left.kop) + ((long long)(right.hrn) * 100 + right.kop);
    return {int(total_kopiiky / 100), int(total_kopiiky % 100)};
}

Money operator-(const Money &left, const Money &right)
{
    long long total_kopiiky = ((long long)(left.hrn) * 100 + left.kop) - ((long long)(right.hrn) * 100 + right.kop);
    return {int(total_kopiiky / 100), int(total_kopiiky % 100)};
}

Money operator*(const Money &price, int multiplier)
{
    long long total_kopiiky = ((long long)(price.hrn) * 100 + price.kop) * multiplier;
    return {int(total_kopiiky / 100), int(total_kopiiky % 100)};
}

bool operator<(const Money &left, const Money &right)
{
    if (left.hrn != right.hrn)
        return left.hrn < right.hrn;
    return left.kop < right.kop;
}

std::ostream &operator<<(std::ostream &os, const Money &money)
{
    char money_text[32];
    sprintf(money_text, "%d.%02d", money.hrn, money.kop);
    return os << money_text;
}

std::ostream &operator<<(std::ostream &os, const Order &order)
{
    char date_text[16];
    sprintf(date_text, "%02d.%02d.%04d",
            order.date.day, order.date.month, order.date.year);

    const char *type_text = "";
    char details_text[32];
    if (order.type == DeviceType::PHONE)
    {
        type_text = "PHONE";
        sprintf(details_text, "IMEI %06d", order.info.imei);
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        type_text = "LAPTOP";
        sprintf(details_text, "SN %s", order.info.serial);
    }
    else
    {
        type_text = "TV";
        sprintf(details_text, "%d inch", order.info.inches);
    }

    const char *status_text = "WAITING";
    if (order.status == Status::REPAIR)
        status_text = "REPAIR";
    else if (order.status == Status::DONE)
        status_text = "DONE";

    char price_text[16];
    sprintf(price_text, "%d.%02d", order.price.hrn, order.price.kop);

    return os << "| " << std::right << std::setw(3) << order.number
              << " | " << std::left << std::setw(15) << order.client.name
              << " | " << std::left << std::setw(10) << order.client.phone_number
              << " | " << std::left << std::setw(10) << date_text
              << " | " << std::left << std::setw(6) << type_text
              << " | " << std::left << std::setw(14) << details_text
              << " | " << std::right << std::setw(2) << order.priority
              << " | " << std::left << std::setw(7) << status_text
              << " | " << std::right << std::setw(9) << price_text
              << " |";
    ;
}

void pushRPN(RPNNode *&stack_top, const Money &value, bool is_integer)
{
    RPNNode *new_node = new RPNNode;
    new_node->value = value;
    new_node->is_integer = is_integer;
    new_node->next = stack_top;
    stack_top = new_node;
}

bool popRPN(RPNNode *&stack_top, Money &value, bool &is_integer)
{
    if (stack_top == nullptr)
        return false;
    RPNNode *removed_node = stack_top;
    value = removed_node->value;
    is_integer = removed_node->is_integer;
    stack_top = stack_top->next;
    delete removed_node;
    return true;
}

void clearRPN(RPNNode *&stack_top)
{
    while (stack_top != nullptr)
    {
        RPNNode *removed_node = stack_top;
        stack_top = stack_top->next;
        delete removed_node;
    }
}

bool checkMoney(const char *token, Money &value, bool &is_integer)
{
    if (token == nullptr || token[0] == '\0')
        return false;

    const char *dot_position = strchr(token, '.');
    if (dot_position == nullptr)
    {
        size_t token_length = strlen(token);
        if (token_length < 1 || token_length > 6)
            return false;
        long long hryvni = 0;
        for (size_t i = 0; i < token_length; i++)
        {
            if (!isdigit(token[i]))
                return false;
            hryvni = hryvni * 10 + (token[i] - '0');
        }
        value = {int(hryvni), 0};
        is_integer = true;
        return true;
    }
    else
    {
        if (strchr(dot_position + 1, '.') != nullptr)
            return false;

        size_t integer_part_length = size_t(dot_position - token);
        size_t fraction_length = strlen(dot_position + 1);
        if (integer_part_length < 1 || integer_part_length > 6 || fraction_length < 1 || fraction_length > 2)
            return false;

        long long hryvni = 0;
        for (size_t i = 0; i < integer_part_length; i++)
        {
            if (!isdigit((token[i])))
                return false;
            hryvni = hryvni * 10 + (token[i] - '0');
        }

        int kopiiky = 0;
        for (size_t i = 0; i < fraction_length; i++)
        {
            if (!isdigit((dot_position[1 + i])))
                return false;
            kopiiky = kopiiky * 10 + (dot_position[1 + i] - '0');
        }
        if (fraction_length == 1)
            kopiiky *= 10;

        value = {int(hryvni), kopiiky};
        is_integer = false;
        return true;
    }
}

bool checkMoneyLimit(const Money &money)
{
    return money.hrn > 100000 || (money.hrn == 100000 && money.kop > 0);
}

bool evalRPN(const char *expr, Money &result)
{
    result = {0, 0};
    if (expr == nullptr)
    {
        std::cout << "Помилка у виразі: порожній вираз." << std::endl;
        return false;
    }

    char expression_copy[256];
    strncpy(expression_copy, expr, sizeof(expression_copy) - 1);
    expression_copy[sizeof(expression_copy) - 1] = '\0';

    RPNNode *number_stack = nullptr;
    char *token = strtok(expression_copy, " \n");

    if (token == nullptr)
    {
        std::cout << "Помилка у виразі: порожній вираз." << std::endl;
        return false;
    }

    while (token != nullptr)
    {
        if (strlen(token) == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*'))
        {
            char operation = token[0];
            Money right_operand, left_operand;
            bool right_is_integer = false, left_is_integer = false;

            if (!popRPN(number_stack, right_operand, right_is_integer) || !popRPN(number_stack, left_operand, left_is_integer))
            {
                std::cout << "Помилка у виразі: для операції «" << operation << "» бракує чисел." << std::endl;
                clearRPN(number_stack);
                result = {0, 0};
                return false;
            }

            Money step_result = {0, 0};
            if (operation == '+')
            {
                step_result = left_operand + right_operand;
                if (checkMoneyLimit(step_result))
                {
                    std::cout << "Помилка у виразі: сума перевищує 100000.00 грн." << std::endl;
                    clearRPN(number_stack);
                    result = {0, 0};
                    return false;
                }
            }
            else if (operation == '-')
            {
                if (left_operand < right_operand)
                {
                    std::cout << "Помилка у виразі: проміжний результат від'ємний." << std::endl;
                    clearRPN(number_stack);
                    result = {0, 0};
                    return false;
                }
                step_result = left_operand - right_operand;
            }
            else if (operation == '*')
            {
                if (!right_is_integer || right_operand.kop != 0 || right_operand.hrn < 1 || right_operand.hrn > 100)
                {
                    std::cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << std::endl;
                    clearRPN(number_stack);
                    result = {0, 0};
                    return false;
                }
                step_result = left_operand * right_operand.hrn;
                if (checkMoneyLimit(step_result))
                {
                    std::cout << "Помилка у виразі: сума перевищує 100000.00 грн." << std::endl;
                    clearRPN(number_stack);
                    result = {0, 0};
                    return false;
                }
            }

            pushRPN(number_stack, step_result, false);
        }
        else
        {
            Money number;
            bool is_integer = false;
            if (!checkMoney(token, number, is_integer))
            {
                std::cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << std::endl;
                clearRPN(number_stack);
                result = {0, 0};
                return false;
            }
            if (checkMoneyLimit(number))
            {
                std::cout << "Помилка у виразі: сума перевищує 100000.00 грн." << std::endl;
                clearRPN(number_stack);
                result = {0, 0};
                return false;
            }
            pushRPN(number_stack, number, is_integer);
        }

        token = strtok(nullptr, " \n");
    }

    int numbers_left = 0;
    for (RPNNode *current_node = number_stack; current_node != nullptr; current_node = current_node->next)
        numbers_left++;

    if (numbers_left != 1)
    {
        std::cout << "Помилка у виразі: у стеку залишилось чисел: " << numbers_left
                  << ", а має бути одне." << std::endl;
        clearRPN(number_stack);
        result = {0, 0};
        return false;
    }

    bool unused_flag = false;
    popRPN(number_stack, result, unused_flag);

    if (result.hrn == 0 && result.kop == 0)
    {
        std::cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << std::endl;
        result = {0, 0};
        return false;
    }

    return true;
}

OrderNode *appendOrder(OrderList &order_list, const Order &new_order)
{
    OrderNode *new_node = new OrderNode;
    new_node->order = new_order;
    new_node->prev = order_list.tail;
    new_node->next = nullptr;

    if (order_list.tail != nullptr)
        order_list.tail->next = new_node;
    else
        order_list.head = new_node;

    order_list.tail = new_node;
    order_list.size++;
    return new_node;
}

OrderNode *findById(const OrderList &order_list, int order_id)
{
    for (OrderNode *current_node = order_list.head; current_node != nullptr; current_node = current_node->next)
    {
        if (current_node->order.number == order_id)
            return current_node;
    }
    return nullptr;
}

void removeOrder(OrderList &order_list, OrderNode *node_to_remove)
{
    if (node_to_remove == nullptr)
        return;

    if (node_to_remove->prev != nullptr)
        node_to_remove->prev->next = node_to_remove->next;
    else
        order_list.head = node_to_remove->next;

    if (node_to_remove->next != nullptr)
        node_to_remove->next->prev = node_to_remove->prev;
    else
        order_list.tail = node_to_remove->prev;

    delete node_to_remove;
    order_list.size--;
}

void reverseOrderList(OrderList &order_list)
{
    OrderNode *current_node = order_list.head;
    while (current_node != nullptr)
    {
        OrderNode *old_previous = current_node->prev;
        current_node->prev = current_node->next;
        current_node->next = old_previous;
        current_node = current_node->prev;
    }
    OrderNode *old_head = order_list.head;
    order_list.head = order_list.tail;
    order_list.tail = old_head;
}

void freeOrderList(OrderList &order_list)
{
    while (order_list.head != nullptr)
    {
        OrderNode *removed_node = order_list.head;
        order_list.head = order_list.head->next;
        delete removed_node;
    }
    order_list.tail = nullptr;
    order_list.size = 0;
}

void enqueueWithPriority(QNode *&queue_head, Order *order)
{
    QNode *new_queue_node = new QNode;
    new_queue_node->order = order;
    new_queue_node->next = nullptr;
    size_t new_priority = order->priority;

    if (queue_head == nullptr || queue_head->order->priority < new_priority)
    {
        new_queue_node->next = queue_head;
        queue_head = new_queue_node;
        return;
    }

    QNode *current_node = queue_head;
    while (current_node->next != nullptr && current_node->next->order->priority >= new_priority)
    {
        current_node = current_node->next;
    }
    new_queue_node->next = current_node->next;
    current_node->next = new_queue_node;
}

Order *dequeueWithPriority(QNode *&queue_head)
{
    if (queue_head == nullptr)
        return nullptr;
    QNode *removed_node = queue_head;
    Order *first_order = removed_node->order;
    queue_head = queue_head->next;
    delete removed_node;
    return first_order;
}

void removeFromQueue(QNode *&queue_head, Order *target_order)
{
    QNode *current_node = queue_head;
    QNode *previous_node = nullptr;

    while (current_node != nullptr)
    {
        if (current_node->order == target_order)
        {
            if (previous_node != nullptr)
                previous_node->next = current_node->next;
            else
                queue_head = current_node->next;
            delete current_node;
            return;
        }
        previous_node = current_node;
        current_node = current_node->next;
    }
}

size_t queueCount(const QNode *queue_head)
{
    size_t count = 0;
    for (const QNode *current_node = queue_head; current_node != nullptr; current_node = current_node->next)
        count++;
    return count;
}

void freeQueue(QNode *&queue_head)
{
    while (queue_head != nullptr)
    {
        QNode *removed_node = queue_head;
        queue_head = queue_head->next;
        delete removed_node;
    }
}

void pushAction(Action *&undo_top, ActionType action_type, const Order &order)
{
    Action *new_action = new Action;
    new_action->type = action_type;
    new_action->order_copy = order;
    new_action->next = undo_top;
    undo_top = new_action;
}

Action *popAction(Action *&undo_top)
{
    if (undo_top == nullptr)
        return nullptr;
    Action *top_action = undo_top;
    undo_top = undo_top->next;
    top_action->next = nullptr;
    return top_action;
}

void freeActions(Action *&undo_top)
{
    while (undo_top != nullptr)
    {
        Action *removed_action = undo_top;
        undo_top = undo_top->next;
        delete removed_action;
    }
}

bool getMasters(int master_count, char **saved_names)
{
    const int INPUT_BUFFER_SIZE = 256;
    int names_read = 0;

    char names_line[INPUT_BUFFER_SIZE];
    if (!std::cin.getline(names_line, INPUT_BUFFER_SIZE))
    {
        std::cout << "Помилка: кількість імен має дорівнювати " << master_count << ", кожне ім'я з латинських літер, до 23 символів." << std::endl;
        return false;
    }

    char *token = strtok(names_line, " \n");
    while (token != nullptr)
    {
        if (names_read >= master_count)
        {
            std::cout << "Помилка: кількість імен має дорівнювати " << master_count << ", кожне ім'я з латинських літер, до 23 символів." << std::endl;
            return false;
        }
        size_t name_length = strlen(token);
        if (name_length > MASTER_NAME_LIMIT)
        {
            std::cout << "Помилка: кількість імен має дорівнювати " << master_count
                      << ", кожне ім'я з латинських літер, до 23 символів." << std::endl;
            return false;
        }
        for (size_t i = 0; i < name_length; i++)
        {
            if (!isalpha(token[i]))
            {
                std::cout << "Помилка: кількість імен має дорівнювати " << master_count << ", кожне ім'я з латинських літер, до 23 символів." << std::endl;
                return false;
            }
        }
        for (int i = 0; i < names_read; i++)
        {
            if (strcmp(saved_names[i], token) == 0)
            {
                std::cout << "Помилка: імена майстрів не повинні повторюватися." << std::endl;
                return false;
            }
        }
        strcpy(saved_names[names_read], token);
        names_read++;
        token = strtok(nullptr, " \n");
    }

    if (names_read != master_count)
    {
        std::cout << "Помилка: кількість імен має дорівнювати " << master_count
                  << ", кожне ім'я з латинських літер, до 23 символів." << std::endl;
        return false;
    }

    return true;
}

Master *addMaster(char **master_names, int master_count)
{
    Master *first_master = nullptr;
    Master *last_master = nullptr;

    for (int i = 0; i < master_count; i++)
    {
        Master *new_master = new Master;
        strcpy(new_master->name, master_names[i]);
        new_master->done_repairs = 0;
        new_master->revenue = {0, 0};

        if (first_master == nullptr)
        {
            first_master = new_master;
            last_master = new_master;
        }
        else
        {
            last_master->next = new_master;
            last_master = new_master;
        }
    }
    last_master->next = first_master;
    return first_master;
}

Master *findMasterByName(Master *masters_head, const char *master_name)
{
    if (masters_head == nullptr)
        return nullptr;
    Master *current_master = masters_head;
    do
    {
        if (strcmp(current_master->name, master_name) == 0)
            return current_master;
        current_master = current_master->next;
    } while (current_master != masters_head);
    return nullptr;
}

void freeMastersRing(Master *&masters_head, int master_count)
{
    if (masters_head == nullptr)
        return;
    for (int i = 0; i < master_count; i++)
    {
        Master *next_master = masters_head->next;
        delete masters_head;
        masters_head = next_master;
    }
    masters_head = nullptr;
}

bool input(char *buffer, int buffer_size)
{
    if (!std::cin.getline(buffer, buffer_size))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

bool isValidDate(const char *date_text, Date &date)
{
    if (strlen(date_text) != 10)
        return false;
    if (date_text[2] != '.' || date_text[5] != '.')
        return false;

    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
            continue;
        if (!isdigit(date_text[i]))
            return false;
    }

    int day = (date_text[0] - '0') * 10 + (date_text[1] - '0');
    int month = (date_text[3] - '0') * 10 + (date_text[4] - '0');
    int year = (date_text[6] - '0') * 1000 + (date_text[7] - '0') * 100 + (date_text[8] - '0') * 10 + (date_text[9] - '0');

    if (year < 2000 || year > 2099 || month < 1 || month > 12)
        return false;

    int days_in_month[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool is_leap_year = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (is_leap_year)
        days_in_month[2] = 29;

    if (day < 1 || day > days_in_month[month])
        return false;

    date = {day, month, year};
    return true;
}

bool checkNumber(const char *number_text, int &number)
{
    size_t text_length = strlen(number_text);
    if (text_length == 0 || text_length > 9)
        return false;
    int parsed_value = 0;
    for (size_t i = 0; i < text_length; i++)
    {
        if (!isdigit(number_text[i]))
            return false;
        parsed_value = parsed_value * 10 + (number_text[i] - '0');
    }
    number = parsed_value;
    return true;
}

Money revenue(const OrderNode *order_node)
{
    if (order_node == nullptr)
        return {0, 0};
    Money revenue_of_rest = revenue(order_node->next);
    if (order_node->order.status == Status::DONE)
        return order_node->order.price + revenue_of_rest;
    return revenue_of_rest;
}

// Пункт 1: додати замовлення
void option1(OrderList &order_list, QNode *&queue_head, Action *&undo_top)
{
    char input_line[256];
    Order new_order;
    new_order.status = Status::WAITING;

    // 1. Ім'я клієнта
    std::cout << "Ім'я клієнта: ";
    if (!input(input_line, sizeof(input_line)))
    {
        std::cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << std::endl;
        return;
    }
    size_t client_name_length = strlen(input_line);
    if (client_name_length < 1 || client_name_length > CLIENT_NAME_LIMIT)
    {
        std::cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << std::endl;
        return;
    }
    for (size_t i = 0; i < client_name_length; i++)
    {
        if (!isalpha(input_line[i]))
        {
            std::cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << std::endl;
            return;
        }
    }
    strcpy(new_order.client.name, input_line);

    // 2. Телефон
    std::cout << "Телефон (10 цифр): ";
    if (!input(input_line, sizeof(input_line)) || strlen(input_line) != 10 || input_line[0] != '0')
    {
        std::cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << std::endl;
        return;
    }
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(input_line[i]))
        {
            std::cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << std::endl;
            return;
        }
    }
    strcpy(new_order.client.phone_number, input_line);

    // 3. Дата прийому
    std::cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!input(input_line, sizeof(input_line)) || !isValidDate(input_line, new_order.date))
    {
        std::cout << "Помилка: некоректна дата." << std::endl;
        return;
    }

    // 4. Тип пристрою
    std::cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!input(input_line, sizeof(input_line)) || strlen(input_line) != 1 || input_line[0] < '1' || input_line[0] > '3')
    {
        std::cout << "Помилка: тип пристрою має бути 1, 2 або 3." << std::endl;
        return;
    }
    new_order.type = DeviceType(input_line[0] - '0');

    // 5. Дані пристрою
    if (new_order.type == DeviceType::PHONE)
    {
        std::cout << "Останні 6 цифр IMEI: ";
        if (!input(input_line, sizeof(input_line)) || strlen(input_line) != 6)
        {
            std::cout << "Помилка: потрібно рівно 6 цифр." << std::endl;
            return;
        }
        int imei_value = 0;
        for (int i = 0; i < 6; i++)
        {
            if (!isdigit(input_line[i]))
            {
                std::cout << "Помилка: потрібно рівно 6 цифр." << std::endl;
                return;
            }
            imei_value = imei_value * 10 + (input_line[i] - '0');
        }
        new_order.info.imei = imei_value;
    }
    else if (new_order.type == DeviceType::LAPTOP)
    {
        std::cout << "Серійний номер: ";
        if (!input(input_line, sizeof(input_line)))
        {
            std::cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << std::endl;
            return;
        }
        size_t serial_length = strlen(input_line);
        if (serial_length < 1 || serial_length > 11)
        {
            std::cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << std::endl;
            return;
        }
        for (size_t i = 0; i < serial_length; i++)
        {
            char symbol = input_line[i];
            if (!((symbol >= 'A' && symbol <= 'Z') || (symbol >= '0' && symbol <= '9')))
            {
                std::cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << std::endl;
                return;
            }
        }
        strcpy(new_order.info.serial, input_line);
    }
    else
    {
        std::cout << "Діагональ (від 19 до 100 дюймів): ";
        int diagonal = 0;
        if (!input(input_line, sizeof(input_line)) || !checkNumber(input_line, diagonal) || diagonal < 19 || diagonal > 100)
        {
            std::cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << std::endl;
            return;
        }
        new_order.info.inches = diagonal;
    }

    // 6. Опис несправності
    std::cout << "Опис несправності: ";
    if (!input(input_line, sizeof(input_line)))
    {
        std::cout << "Помилка: опис несправності має містити від 1 до 80 символів." << std::endl;
        return;
    }
    size_t problem_length = strlen(input_line);
    if (problem_length < 1 || problem_length > 80)
    {
        std::cout << "Помилка: опис несправності має містити від 1 до 80 символів." << std::endl;
        return;
    }
    strcpy(new_order.problem, input_line);

    // 7. Пріоритет
    std::cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!input(input_line, sizeof(input_line)) || strlen(input_line) != 1 || input_line[0] < '1' || input_line[0] > '3')
    {
        std::cout << "Помилка: пріоритет має бути 1, 2 або 3." << std::endl;
        return;
    }
    new_order.priority = size_t(input_line[0] - '0');

    // 8. Вартість (ОПЗ)
    std::cout << "Вартість (обернений польський запис): ";
    if (!input(input_line, sizeof(input_line)))
    {
        std::cout << "Помилка у виразі: порожній вираз." << std::endl;
        return;
    }
    if (!evalRPN(input_line, new_order.price))
        return;

    new_order.number = next_order_number++;
    OrderNode *added_node = appendOrder(order_list, new_order);
    enqueueWithPriority(queue_head, &added_node->order);
    pushAction(undo_top, ActionType::ADD, new_order);

    std::cout << "Замовлення №" << new_order.number << " додано: вартість " << new_order.price << " грн, у черзі на ремонт: " << queueCount(queue_head) << "." << std::endl;
}

// Пункт 2: журнал замовлень
void option2(const OrderList &order_list, const QNode *queue_head)
{
    if (order_list.head == nullptr)
    {
        std::cout << "Журнал порожній." << std::endl;
        return;
    }

    const char *separator_line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    std::cout << separator_line << std::endl
              << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
              << separator_line << std::endl;

    for (const OrderNode *current_node = order_list.head; current_node != nullptr; current_node = current_node->next)
        std::cout << current_node->order << std::endl;

    std::cout << separator_line << std::endl
              << "Усього замовлень: " << order_list.size << ", у черзі на ремонт: " << queueCount(queue_head) << std::endl;
}

// Пункт 3: видати замовлення майстру
void option3(QNode *&queue_head, Master *&next_master)
{
    if (queue_head == nullptr)
    {
        std::cout << "Черга на ремонт порожня." << std::endl;
        return;
    }

    Order *order_to_assign = dequeueWithPriority(queue_head);
    order_to_assign->status = Status::REPAIR;
    strcpy(order_to_assign->master_name, next_master->name);

    Master *assigned_master = next_master;
    next_master = next_master->next;

    std::cout << "Замовлення №" << order_to_assign->number << " (пріоритет " << order_to_assign->priority << ") передано майстру " << assigned_master->name << ".\n"
              << "Несправність: " << order_to_assign->problem << "\n"
              << "У черзі залишилось: " << queueCount(queue_head) << std::endl;
}

// Пункт 4: завершити ремонт
void option4(OrderList &order_list, Master *masters_head)
{
    char input_line[64];
    std::cout << "Номер замовлення: ";
    int order_id = 0;
    if (!input(input_line, sizeof(input_line)) || !checkNumber(input_line, order_id))
    {
        std::cout << "Помилка: номер замовлення має бути цілим числом." << std::endl;
        return;
    }

    OrderNode *order_node = findById(order_list, order_id);
    if (order_node == nullptr)
    {
        std::cout << "Замовлення №" << order_id << " не знайдено." << std::endl;
        return;
    }

    if (order_node->order.status == Status::WAITING)
    {
        std::cout << "Замовлення №" << order_id << " ще не передано майстру." << std::endl;
        return;
    }

    if (order_node->order.status == Status::DONE)
    {
        std::cout << "Замовлення №" << order_id << " уже завершено." << std::endl;
        return;
    }

    order_node->order.status = Status::DONE;
    Master *responsible_master = findMasterByName(masters_head, order_node->order.master_name);
    if (responsible_master != nullptr)
    {
        responsible_master->done_repairs++;
        responsible_master->revenue = responsible_master->revenue + order_node->order.price;
        std::cout << "Ремонт замовлення №" << order_id << " завершено. Майстер " << responsible_master->name << ": виконано " << responsible_master->done_repairs << ", виручка " << responsible_master->revenue << " грн." << std::endl;
    }
}

// Пункт 5: видалити замовлення
void option5(OrderList &order_list, QNode *&queue_head, Action *&undo_top)
{
    char input_line[64];
    std::cout << "Номер замовлення: ";
    int order_id = 0;
    if (!input(input_line, sizeof(input_line)) || !checkNumber(input_line, order_id))
    {
        std::cout << "Помилка: номер замовлення має бути цілим числом." << std::endl;
        return;
    }

    OrderNode *order_node = findById(order_list, order_id);
    if (order_node == nullptr)
    {
        std::cout << "Замовлення №" << order_id << " не знайдено." << std::endl;
        return;
    }

    if (order_node->order.status != Status::WAITING)
    {
        std::cout << "Видалити можна лише замовлення, яке очікує в черзі." << std::endl;
        return;
    }

    pushAction(undo_top, ActionType::REMOVE, order_node->order);
    removeFromQueue(queue_head, &order_node->order);
    removeOrder(order_list, order_node);

    std::cout << "Замовлення №" << order_id << " видалено. У журналі: " << order_list.size << ", у черзі: " << queueCount(queue_head) << "." << std::endl;
}

// Пункт 6: скасувати останню дію
void option6(OrderList &order_list, QNode *&queue_head, Action *&undo_top)
{
    if (undo_top == nullptr)
    {
        std::cout << "Немає дій для скасування." << std::endl;
        return;
    }

    Action *last_action = popAction(undo_top);
    if (last_action->type == ActionType::ADD)
    {
        OrderNode *order_node = findById(order_list, last_action->order_copy.number);
        if (order_node != nullptr && order_node->order.status == Status::WAITING)
        {
            removeFromQueue(queue_head, &order_node->order);
            removeOrder(order_list, order_node);
            std::cout << "Скасовано додавання замовлення №" << last_action->order_copy.number << ": його вилучено з журналу і черги." << std::endl;
        }
        else
        {
            std::cout << "Додавання замовлення №" << last_action->order_copy.number << " скасувати неможливо: його вже передано майстру." << std::endl;
        }
    }
    else
    {
        OrderNode *restored_node = appendOrder(order_list, last_action->order_copy);
        enqueueWithPriority(queue_head, &restored_node->order);
        std::cout << "Скасовано видалення замовлення №" << last_action->order_copy.number << ": його повернуто в кінець журналу і в чергу." << std::endl;
    }

    delete last_action;
}

// Пункт 7: звіт
void option7(const OrderList &order_list, Master *next_master)
{
    if (order_list.size == 0)
    {
        std::cout << "Журнал порожній." << std::endl;
        return;
    }

    Order **sorted_orders = new Order *[order_list.size];
    size_t fill_index = 0;
    for (OrderNode *current_node = order_list.head; current_node != nullptr; current_node = current_node->next)
        sorted_orders[fill_index++] = &(current_node->order);

    // Сортування вставкою
    for (size_t sorted_count = 1; sorted_count < order_list.size; sorted_count++)
    {
        Order *current_order = sorted_orders[sorted_count];
        size_t position = sorted_count;
        while (position > 0)
        {
            bool should_shift = false;
            if (sorted_orders[position - 1]->price < current_order->price)
                should_shift = true;
            else if (!(current_order->price < sorted_orders[position - 1]->price) && sorted_orders[position - 1]->number > current_order->number)
                should_shift = true;

            if (!should_shift)
                break;

            sorted_orders[position] = sorted_orders[position - 1];
            position--;
        }
        sorted_orders[position] = current_order;
    }

    std::cout << "Замовлення за вартістю:\n";
    for (size_t i = 0; i < order_list.size; i++)
    {
        char price_text[16];
        sprintf(price_text, "%d.%02d",
                sorted_orders[i]->price.hrn, sorted_orders[i]->price.kop);
        const char *status_text = "WAITING";
        if (sorted_orders[i]->status == Status::REPAIR)
            status_text = "REPAIR";
        else if (sorted_orders[i]->status == Status::DONE)
            status_text = "DONE";

        std::cout << "  №" << std::left << std::setw(5) << sorted_orders[i]->number << std::right << std::setw(9) << price_text << " грн  " << status_text << "\n";
    }

    Money price_difference = sorted_orders[0]->price - sorted_orders[order_list.size - 1]->price;
    delete[] sorted_orders;

    Money total_revenue = revenue(order_list.head);

    std::cout << "Різниця між найдорожчим і найдешевшим: " << price_difference << " грн\n"
              << "Виручка за завершеними ремонтами: " << total_revenue << " грн\n"
              << "Майстри, починаючи з наступного в черзі:\n";

    Master *current_master = next_master;
    do
    {
        std::cout << "  " << std::left << std::setw(12) << current_master->name << " виконано: " << current_master->done_repairs << ", виручка: " << current_master->revenue << " грн\n";
        current_master = current_master->next;
    } while (current_master != next_master);
}

// Пункт 8: розвернути журнал
void option8(OrderList &order_list)
{
    if (order_list.head == nullptr)
    {
        std::cout << "Журнал порожній." << std::endl;
        return;
    }

    reverseOrderList(order_list);
    std::cout << "Журнал розвернуто: тепер першим іде замовлення №" << order_list.head->order.number << ", останнім №" << order_list.tail->order.number << "." << std::endl;
}

int main()
{
    char master_count_line[32];
    int master_count = 0;

    std::cout << "Кількість майстрів (від 1 до 5): ";
    if (!input(master_count_line, sizeof(master_count_line)) ||
        strlen(master_count_line) != 1 ||
        master_count_line[0] < '1' || master_count_line[0] > '0' + MAX_MASTERS)
    {
        std::cout << "Помилка: кількість майстрів повинна бути цілим числом від 1 до 5." << std::endl;
        return 1;
    }
    master_count = master_count_line[0] - '0';

    char **master_names = new char *[master_count];
    for (int i = 0; i < master_count; i++)
        master_names[i] = new char[MASTER_NAME_LIMIT + 1];

    std::cout << "Імена майстрів через пробіл: ";
    if (!getMasters(master_count, master_names))
    {
        for (int i = 0; i < master_count; i++)
            delete[] master_names[i];
        delete[] master_names;
        return 1;
    }

    Master *masters_head = addMaster(master_names, master_count);
    Master *next_master = masters_head;

    for (int i = 0; i < master_count; i++)
        delete[] master_names[i];
    delete[] master_names;

    OrderList order_list;
    QNode *queue_head = nullptr;
    Action *undo_top = nullptr;

    int input = -1;
    do
    {
        std::cout << "1\tДодати замовлення\n"
                  << "2\tЖурнал замовлень\n"
                  << "3\tВидати замовлення майстру\n"
                  << "4\tЗавершити ремонт\n"
                  << "5\tВидалити замовлення\n"
                  << "6\tСкасувати останню дію\n"
                  << "7\tЗвіт\n"
                  << "8\tРозвернути журнал\n"
                  << "0\tВийти\n";

        char menu_input[16];
        while (true)
        {
            std::cout << "Ваш вибір: ";
            if (!std::cin.getline(menu_input, sizeof(menu_input)))
            {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Помилка: введіть номер пункту меню." << std::endl;
                continue;
            }

            bool is_number = (menu_input[0] != '\0' && strlen(menu_input) <= 9);
            int parsed_number = 0;
            for (int i = 0; menu_input[i] != '\0'; i++)
            {
                if (!isdigit(menu_input[i]))
                {
                    is_number = false;
                    break;
                }
                parsed_number = parsed_number * 10 + (menu_input[i] - '0');
            }

            if (is_number)
            {
                input = parsed_number;
                break;
            }

            std::cout << "Помилка: введіть номер пункту меню." << std::endl;
        }

        switch (input)
        {
        case 1:
            option1(order_list, queue_head, undo_top);
            break;
        case 2:
            option2(order_list, queue_head);
            break;
        case 3:
            option3(queue_head, next_master);
            break;
        case 4:
            option4(order_list, masters_head);
            break;
        case 5:
            option5(order_list, queue_head, undo_top);
            break;
        case 6:
            option6(order_list, queue_head, undo_top);
            break;
        case 7:
            option7(order_list, next_master);
            break;
        case 8:
            option8(order_list);
            break;
        case 0:
            break;
        default:
            std::cout << "Помилка: пункту " << input << " немає в меню." << std::endl;
            break;
        }
    } while (input != 0);

    freeOrderList(order_list);
    freeQueue(queue_head);
    freeActions(undo_top);
    freeMastersRing(masters_head, master_count);

    return 0;
}