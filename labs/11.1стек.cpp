
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* top = nullptr;

// Добавление элемента на вершину стека
void push(int x) {
    Node* p = new Node{x, top};
    top = p;
}

// Добавление элемента в основание стека
void addBottom(int x) {
    Node* p = new Node{x, nullptr};

    if (top == nullptr) {
        top = p;
        return;
    }

    Node* q = top;

    while (q->next != nullptr)
        q = q->next;

    q->next = p;
}

// Вывод стека
void print() {
    Node* p = top;

    if (p == nullptr) {
        cout << "Стек пуст\n";
        return;
    }

    cout << "Стек (сверху вниз): ";

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// Получение длины стека
int length() {
    int n = 0;
    Node* p = top;

    while (p != nullptr) {
        n++;
        p = p->next;
    }

    return n;
}

// Добавление элемента по индексу
void addIndex(int index, int x) {
    if (index < 0 || index > length()) {
        cout << "Некорректный индекс\n";
        return;
    }

    if (index == 0) {
        push(x);
        return;
    }

    if (index == length()) {
        addBottom(x);
        return;
    }

    Node* p = top;

    for (int i = 0; i < index - 1; i++)
        p = p->next;

    Node* q = new Node{x, p->next};
    p->next = q;
}

// Добавление перед заданным элементом
void addBefore(int value, int x) {
    Node* p = top;

    if (top == nullptr) {
        cout << "Стек пуст\n";
        return;
    }

    if (top->data == value) {
        push(x);
        return;
    }

    while (p->next != nullptr && p->next->data != value)
        p = p->next;

    if (p->next == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    Node* q = new Node{x, p->next};
    p->next = q;
}

// Добавление после заданного элемента
void addAfter(int value, int x) {
    Node* p = top;

    while (p != nullptr && p->data != value)
        p = p->next;

    if (p == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    Node* q = new Node{x, p->next};
    p->next = q;
}

// Добавление k элементов с заданного индекса
void addK(int index, int k) {
    if (index < 0 || index > length() || k < 0) {
        cout << "Некорректные данные\n";
        return;
    }

    for (int i = 0; i < k; i++) {
        int x;
        cout << "Введите элемент: ";
        cin >> x;
        addIndex(index + i, x);
    }
}

// Удаление k элементов с заданного индекса
void deleteK(int index, int k) {
    if (index < 0 || k < 0 || index + k > length()) {
        cout << "Некорректные данные\n";
        return;
    }

    for (int i = 0; i < k; i++) {
        Node* p = top;

        if (index == 0) {
            top = top->next;
            delete p;
        }
        else {
            for (int j = 0; j < index - 1; j++)
                p = p->next;

            Node* q = p->next;
            p->next = q->next;
            delete q;
        }
    }
}

// Сортировка методом вставки
void sort(bool ascending) {
    Node* sorted = nullptr;
    Node* current = top;

    while (current != nullptr) {
        Node* next = current->next;
        Node** p = &sorted;

        while (*p != nullptr &&
              (ascending ? (*p)->data <= current->data
                         : (*p)->data >= current->data)) {
            p = &((*p)->next);
        }

        current->next = *p;
        *p = current;

        current = next;
    }

    top = sorted;
}

// Полное удаление стека
void clear() {
    while (top != nullptr) {
        Node* p = top;
        top = top->next;
        delete p;
    }
}

// Основная программа
int main() {
    int choice, x, index, k, value;

    do {
        cout << "\n===== МЕНЮ СТЕКА =====\n";
        cout << "1. Добавить на вершину\n";
        cout << "2. Добавить в основание\n";
        cout << "3. Добавить по индексу\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Добавить k элементов\n";
        cout << "7. Удалить k элементов\n";
        cout << "8. Сортировка по возрастанию\n";
        cout << "9. Сортировка по убыванию\n";
        cout << "10. Вывести стек\n";
        cout << "11. Удалить весь стек\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введите число: ";
            cin >> x;
            push(x);
            break;

        case 2:
            cout << "Введите число: ";
            cin >> x;
            addBottom(x);
            break;

        case 3:
            cout << "Введите индекс и число: ";
            cin >> index >> x;
            addIndex(index, x);
            break;

        case 4:
            cout << "Введите значение элемента и новое число: ";
            cin >> value >> x;
            addBefore(value, x);
            break;

        case 5:
            cout << "Введите значение элемента и новое число: ";
            cin >> value >> x;
            addAfter(value, x);
            break;

        case 6:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;
            addK(index, k);
            break;

        case 7:
            cout << "Введите индекс и количество элементов: ";
            cin >> index >> k;
            deleteK(index, k);
            break;

        case 8:
            sort(true);
            cout << "Сортировка выполнена\n";
            break;

        case 9:
            sort(false);
            cout << "Сортировка выполнена\n";
            break;

        case 10:
            print();
            break;

        case 11:
            clear();
            cout << "Стек удалён\n";
            break;

        case 0:
            clear();
            cout << "Выход из программы\n";
            break;

        default:
            cout << "Неверный пункт меню\n";
        }

    } while (choice != 0);

    return 0;
}
