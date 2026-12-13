#include <iostream>
using namespace std;

// Однонаправленный список
struct Node1 {
    int data;
    Node1* next;
};

// Двунаправленный список
struct Node2 {
    int data;
    Node2* next;
    Node2* prev;
};

// ---------- ОДНОНАПРАВЛЕННЫЙ СПИСОК ----------

// Добавление в начало
void addFirst1(Node1*& head, int x) {
    Node1* p = new Node1;
    p->data = x;
    p->next = head;
    head = p;
}

// Добавление в конец
void addLast1(Node1*& head, int x) {
    Node1* p = new Node1;
    p->data = x;
    p->next = nullptr;

    if (head == nullptr) {
        head = p;
        return;
    }

    Node1* t = head;
    while (t->next != nullptr)
        t = t->next;

    t->next = p;
}

// Подсчёт элементов
int length1(Node1* head) {
    int n = 0;
    while (head != nullptr) {
        n++;
        head = head->next;
    }
    return n;
}

// Добавление по индексу
bool addIndex1(Node1*& head, int x, int index) {
    int n = length1(head);

    if (index < 0 || index > n)
        return false;

    if (index == 0) {
        addFirst1(head, x);
        return true;
    }

    Node1* t = head;

    for (int i = 0; i < index - 1; i++)
        t = t->next;

    Node1* p = new Node1;
    p->data = x;
    p->next = t->next;
    t->next = p;

    return true;
}

// Добавление перед заданным элементом
bool addBefore1(Node1*& head, int value, int x) {
    if (head == nullptr)
        return false;

    if (head->data == value) {
        addFirst1(head, x);
        return true;
    }

    Node1* t = head;

    while (t->next != nullptr && t->next->data != value)
        t = t->next;

    if (t->next == nullptr)
        return false;

    Node1* p = new Node1;
    p->data = x;
    p->next = t->next;
    t->next = p;

    return true;
}

// Добавление после заданного элемента
bool addAfter1(Node1*& head, int value, int x) {
    Node1* t = head;

    while (t != nullptr && t->data != value)
        t = t->next;

    if (t == nullptr)
        return false;

    Node1* p = new Node1;
    p->data = x;
    p->next = t->next;
    t->next = p;

    return true;
}

// Добавление k элементов с заданного индекса
bool addK1(Node1*& head, int index, int values[], int k) {
    int n = length1(head);

    if (index < 0 || index > n || k < 0)
        return false;

    for (int i = 0; i < k; i++)
        addIndex1(head, values[i], index + i);

    return true;
}

// Удаление k элементов с заданного индекса
bool deleteK1(Node1*& head, int index, int k) {
    int n = length1(head);

    if (index < 0 || k < 0 || index + k > n)
        return false;

    Node1* t = head;

    if (index == 0) {
        for (int i = 0; i < k; i++) {
            Node1* p = head;
            head = head->next;
            delete p;
        }
        return true;
    }

    for (int i = 0; i < index - 1; i++)
        t = t->next;

    for (int i = 0; i < k; i++) {
        Node1* p = t->next;
        t->next = p->next;
        delete p;
    }

    return true;
}

// Сортировка методом вставки
void sort1(Node1*& head, bool ascending) {
    Node1* sorted = nullptr;

    while (head != nullptr) {
        Node1* p = head;
        head = head->next;
        p->next = nullptr;

        bool goesFirst = sorted == nullptr ||
            (ascending ? p->data < sorted->data : p->data > sorted->data);

        if (goesFirst) {
            p->next = sorted;
            sorted = p;
        }
        else {
            Node1* t = sorted;

            while (t->next != nullptr &&
                (ascending ? t->next->data <= p->data :
                    t->next->data >= p->data))
                t = t->next;

            p->next = t->next;
            t->next = p;
        }
    }

    head = sorted;
}

// Вывод списка
void print1(Node1* head) {
    if (head == nullptr) {
        cout << "Список пуст.\n";
        return;
    }

    while (head != nullptr) {
        cout << head->data << " ";
        head = head->next;
    }

    cout << endl;
}

// Удаление всего списка
void clear1(Node1*& head) {
    while (head != nullptr) {
        Node1* p = head;
        head = head->next;
        delete p;
    }
}

// Создание списка
void create1(Node1*& head) {
    clear1(head);

    int n, x;

    cout << "Количество элементов: ";
    cin >> n;

    if (n < 0) {
        cout << "Количество не может быть отрицательным.\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i << ": ";
        cin >> x;
        addLast1(head, x);
    }
}

// ---------- ДВУНАПРАВЛЕННЫЙ СПИСОК ----------

// Добавление в начало
void addFirst2(Node2*& head, Node2*& tail, int x) {
    Node2* p = new Node2;
    p->data = x;
    p->prev = nullptr;
    p->next = head;

    if (head != nullptr)
        head->prev = p;
    else
        tail = p;

    head = p;
}

// Добавление в конец
void addLast2(Node2*& head, Node2*& tail, int x) {
    Node2* p = new Node2;
    p->data = x;
    p->next = nullptr;
    p->prev = tail;

    if (tail != nullptr)
        tail->next = p;
    else
        head = p;

    tail = p;
}

// Подсчёт элементов
int length2(Node2* head) {
    int n = 0;

    while (head != nullptr) {
        n++;
        head = head->next;
    }

    return n;
}

// Добавление по индексу
bool addIndex2(Node2*& head, Node2*& tail, int x, int index) {
    int n = length2(head);

    if (index < 0 || index > n)
        return false;

    if (index == 0) {
        addFirst2(head, tail, x);
        return true;
    }

    if (index == n) {
        addLast2(head, tail, x);
        return true;
    }

    Node2* t = head;

    for (int i = 0; i < index; i++)
        t = t->next;

    Node2* p = new Node2;
    p->data = x;
    p->next = t;
    p->prev = t->prev;

    t->prev->next = p;
    t->prev = p;

    return true;
}

// Добавление перед заданным элементом
bool addBefore2(Node2*& head, Node2*& tail, int value, int x) {
    Node2* t = head;

    while (t != nullptr && t->data != value)
        t = t->next;

    if (t == nullptr)
        return false;

    if (t == head) {
        addFirst2(head, tail, x);
        return true;
    }

    Node2* p = new Node2;
    p->data = x;
    p->prev = t->prev;
    p->next = t;

    t->prev->next = p;
    t->prev = p;

    return true;
}

// Добавление после заданного элемента
bool addAfter2(Node2*& head, Node2*& tail, int value, int x) {
    Node2* t = head;

    while (t != nullptr && t->data != value)
        t = t->next;

    if (t == nullptr)
        return false;

    if (t == tail) {
        addLast2(head, tail, x);
        return true;
    }

    Node2* p = new Node2;
    p->data = x;
    p->next = t->next;
    p->prev = t;

    t->next->prev = p;
    t->next = p;

    return true;
}

// Добавление k элементов с заданного индекса
bool addK2(Node2*& head, Node2*& tail, int index, int values[], int k) {
    int n = length2(head);

    if (index < 0 || index > n || k < 0)
        return false;

    for (int i = 0; i < k; i++)
        addIndex2(head, tail, values[i], index + i);

    return true;
}

// Удаление k элементов с заданного индекса
bool deleteK2(Node2*& head, Node2*& tail, int index, int k) {
    int n = length2(head);

    if (index < 0 || k < 0 || index + k > n)
        return false;

    if (k == 0)
        return true;

    Node2* t = head;

    for (int i = 0; i < index; i++)
        t = t->next;

    for (int i = 0; i < k; i++) {
        Node2* p = t;
        t = t->next;

        if (p->prev != nullptr)
            p->prev->next = p->next;
        else
            head = p->next;

        if (p->next != nullptr)
            p->next->prev = p->prev;
        else
            tail = p->prev;

        delete p;
    }

    return true;
}

// Сортировка методом вставки
void sort2(Node2*& head, Node2*& tail, bool ascending) {
    Node2* sortedHead = nullptr;
    Node2* sortedTail = nullptr;

    while (head != nullptr) {
        Node2* p = head;
        head = head->next;

        if (head != nullptr)
            head->prev = nullptr;

        p->next = nullptr;
        p->prev = nullptr;

        bool goesFirst = sortedHead == nullptr ||
            (ascending ? p->data < sortedHead->data :
                p->data > sortedHead->data);

        if (goesFirst) {
            p->next = sortedHead;

            if (sortedHead != nullptr)
                sortedHead->prev = p;
            else
                sortedTail = p;

            sortedHead = p;
        }
        else {
            Node2* t = sortedHead;

            while (t->next != nullptr &&
                (ascending ? t->next->data <= p->data :
                    t->next->data >= p->data))
                t = t->next;

            p->next = t->next;
            p->prev = t;

            if (t->next != nullptr)
                t->next->prev = p;
            else
                sortedTail = p;

            t->next = p;
        }
    }

    head = sortedHead;
    tail = sortedTail;
}

// Вывод списка в обе стороны
void print2(Node2* head) {
    if (head == nullptr) {
        cout << "Список пуст.\n";
        return;
    }

    Node2* t = head;

    cout << "Слева направо: ";

    while (t != nullptr) {
        cout << t->data << " ";

        if (t->next == nullptr)
            break;

        t = t->next;
    }

    cout << "\nСправа налево: ";

    while (t != nullptr) {
        cout << t->data << " ";
        t = t->prev;
    }

    cout << endl;
}

// Удаление всего списка
void clear2(Node2*& head, Node2*& tail) {
    while (head != nullptr) {
        Node2* p = head;
        head = head->next;
        delete p;
    }

    tail = nullptr;
}

// Создание списка
void create2(Node2*& head, Node2*& tail) {
    clear2(head, tail);

    int n, x;

    cout << "Количество элементов: ";
    cin >> n;

    if (n < 0) {
        cout << "Количество не может быть отрицательным.\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i << ": ";
        cin >> x;
        addLast2(head, tail, x);
    }
}

// ---------- МЕНЮ ОДНОНАПРАВЛЕННОГО СПИСКА ----------

void menu1(Node1*& head) {
    int choice, x, index, value, k;

    do {
        cout << "\n--- ОДНОНАПРАВЛЕННЫЙ СПИСОК ---\n";
        cout << "1. Создать список заново\n";
        cout << "2. Добавить в начало\n";
        cout << "3. Добавить в конец\n";
        cout << "4. Добавить по индексу\n";
        cout << "5. Добавить перед заданным элементом\n";
        cout << "6. Добавить после заданного элемента\n";
        cout << "7. Добавить k элементов с индекса\n";
        cout << "8. Удалить k элементов с индекса\n";
        cout << "9. Вывести список\n";
        cout << "10. Сортировать по возрастанию\n";
        cout << "11. Сортировать по убыванию\n";
        cout << "12. Удалить весь список\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";

        cin >> choice;

        switch (choice) {
        case 1:
            create1(head);
            break;

        case 2:
            cout << "Значение: ";
            cin >> x;
            addFirst1(head, x);
            break;

        case 3:
            cout << "Значение: ";
            cin >> x;
            addLast1(head, x);
            break;

        case 4:
            cout << "Значение и индекс: ";
            cin >> x >> index;

            if (!addIndex1(head, x, index))
                cout << "Неверный индекс.\n";
            break;

        case 5:
            cout << "Новое значение и искомый элемент: ";
            cin >> x >> value;

            if (!addBefore1(head, value, x))
                cout << "Элемент не найден.\n";
            break;

        case 6:
            cout << "Новое значение и искомый элемент: ";
            cin >> x >> value;

            if (!addAfter1(head, value, x))
                cout << "Элемент не найден.\n";
            break;

        case 7:
            cout << "Индекс и количество: ";
            cin >> index >> k;

            if (k < 0) {
                cout << "Неверное количество.\n";
                break;
            }

            {
                int* a = new int[k];

                for (int i = 0; i < k; i++) {
                    cout << "Элемент " << i + 1 << ": ";
                    cin >> a[i];
                }

                if (!addK1(head, index, a, k))
                    cout << "Неверный индекс.\n";

                delete[] a;
            }
            break;

        case 8:
            cout << "Индекс и количество: ";
            cin >> index >> k;

            if (!deleteK1(head, index, k))
                cout << "Некорректные индекс или количество.\n";
            break;

        case 9:
            print1(head);
            break;

        case 10:
            sort1(head, true);
            cout << "Список отсортирован по возрастанию.\n";
            break;

        case 11:
            sort1(head, false);
            cout << "Список отсортирован по убыванию.\n";
            break;

        case 12:
            clear1(head);
            cout << "Список очищен.\n";
            break;

        case 0:
            break;

        default:
            cout << "Нет такого пункта.\n";
        }

    } while (choice != 0);
}

// ---------- МЕНЮ ДВУНАПРАВЛЕННОГО СПИСКА ----------

void menu2(Node2*& head, Node2*& tail) {
    int choice, x, index, value, k;

    do {
        cout << "\n--- ДВУНАПРАВЛЕННЫЙ СПИСОК ---\n";
        cout << "1. Создать список заново\n";
        cout << "2. Добавить в начало\n";
        cout << "3. Добавить в конец\n";
        cout << "4. Добавить по индексу\n";
        cout << "5. Добавить перед заданным элементом\n";
        cout << "6. Добавить после заданного элемента\n";
        cout << "7. Добавить k элементов с индекса\n";
        cout << "8. Удалить k элементов с индекса\n";
        cout << "9. Вывести список\n";
        cout << "10. Сортировать по возрастанию\n";
        cout << "11. Сортировать по убыванию\n";
        cout << "12. Удалить весь список\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";

        cin >> choice;

        switch (choice) {
        case 1:
            create2(head, tail);
            break;

        case 2:
            cout << "Значение: ";
            cin >> x;
            addFirst2(head, tail, x);
            break;

        case 3:
            cout << "Значение: ";
            cin >> x;
            addLast2(head, tail, x);
            break;

        case 4:
            cout << "Значение и индекс: ";
            cin >> x >> index;

            if (!addIndex2(head, tail, x, index))
                cout << "Неверный индекс.\n";
            break;

        case 5:
            cout << "Новое значение и искомый элемент: ";
            cin >> x >> value;

            if (!addBefore2(head, tail, value, x))
                cout << "Элемент не найден.\n";
            break;

        case 6:
            cout << "Новое значение и искомый элемент: ";
            cin >> x >> value;

            if (!addAfter2(head, tail, value, x))
                cout << "Элемент не найден.\n";
            break;

        case 7:
            cout << "Индекс и количество: ";
            cin >> index >> k;

            if (k < 0) {
                cout << "Неверное количество.\n";
                break;
            }

            {
                int* a = new int[k];

                for (int i = 0; i < k; i++) {
                    cout << "Элемент " << i + 1 << ": ";
                    cin >> a[i];
                }

                if (!addK2(head, tail, index, a, k))
                    cout << "Неверный индекс.\n";

                delete[] a;
            }
            break;

        case 8:
            cout << "Индекс и количество: ";
            cin >> index >> k;

            if (!deleteK2(head, tail, index, k))
                cout << "Некорректные индекс или количество.\n";
            break;

        case 9:
            print2(head);
            break;

        case 10:
            sort2(head, tail, true);
            cout << "Список отсортирован по возрастанию.\n";
            break;

        case 11:
            sort2(head, tail, false);
            cout << "Список отсортирован по убыванию.\n";
            break;

        case 12:
            clear2(head, tail);
            cout << "Список очищен.\n";
            break;

        case 0:
            break;

        default:
            cout << "Нет такого пункта.\n";
        }

    } while (choice != 0);
}

// ---------- ГЛАВНАЯ ФУНКЦИЯ ----------

int main() {
    Node1* head1 = nullptr;

    Node2* head2 = nullptr;
    Node2* tail2 = nullptr;

    int choice;

    do {
        cout << "\n===== ЛАБОРАТОРНАЯ РАБОТА № 11 =====\n";
        cout << "1. Однонаправленный список\n";
        cout << "2. Двунаправленный список\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        cin >> choice;

        switch (choice) {
        case 1:
            menu1(head1);
            break;

        case 2:
            menu2(head2, tail2);
            break;

        case 0:
            break;

        default:
            cout << "Нет такого пункта.\n";
        }

    } while (choice != 0);

    clear1(head1);
    clear2(head2, tail2);

    return 0;
}