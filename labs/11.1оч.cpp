#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* front = nullptr;
Node* rear = nullptr;

// Добавление элемента в начало очереди
void addFirst(int x) {
    Node* p = new Node{x, front};
    front = p;

    if (rear == nullptr)
        rear = p;
}

// Добавление элемента в конец очереди
void addLast(int x) {
    Node* p = new Node{x, nullptr};

    if (rear == nullptr) {
        front = rear = p;
    }
    else {
        rear->next = p;
        rear = p;
    }
}

// Вывод очереди
void print() {
    Node* p = front;

    if (p == nullptr) {
        cout << "Очередь пуста\n";
        return;
    }

    cout << "Очередь: ";
    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// Получение длины очереди
int length() {
    int n = 0;
    Node* p = front;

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
        addFirst(x);
        return;
    }

    if (index == length()) {
        addLast(x);
        return;
    }

    Node* p = front;

    for (int i = 0; i < index - 1; i++)
        p = p->next;

    Node* q = new Node{x, p->next};
    p->next = q;
}

// Добавление перед заданным элементом
void addBefore(int value, int x) {
    Node* p = front;

    if (front == nullptr) {
        cout << "Очередь пуста\n";
        return;
    }

    if (front->data == value) {
        addFirst(x);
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
    Node* p = front;

    while (p != nullptr && p->data != value)
        p = p->next;

    if (p == nullptr) {
        cout << "Элемент не найден\n";
        return;
    }

    Node* q = new Node{x, p->next};
    p->next = q;

    if (rear == p)
        rear = q;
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
        Node* p = front;

        if (index == 0) {
            front = front->next;
            delete p;

            if (front == nullptr)
                rear = nullptr;
        }
        else {
            for (int j = 0; j < index - 1; j++)
                p = p->next;

            Node* q = p->next;
            p->next = q->next;

            if (q == rear)
                rear = p;

            delete q;
        }
    }
}

// Сортировка методом вставки
void sort(bool ascending) {
    Node* sorted = nullptr;
    Node* current = front;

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

    front = sorted;
    rear = front;

    while (rear != nullptr && rear->next != nullptr)
        rear = rear->next;
}

// Полное удаление очереди
void clear() {
    while (front != nullptr) {
        Node* p = front;
        front = front->next;
        delete p;
    }

    rear = nullptr;
}

// Основная программа
int main() {
    int choice, x, index, k, value;

    do {
        cout << "\n===== МЕНЮ ОЧЕРЕДИ =====\n";
        cout << "1. Добавить в начало\n";
        cout << "2. Добавить в конец\n";
        cout << "3. Добавить по индексу\n";
        cout << "4. Добавить перед элементом\n";
        cout << "5. Добавить после элемента\n";
        cout << "6. Добавить k элементов\n";
        cout << "7. Удалить k элементов\n";
        cout << "8. Сортировка по возрастанию\n";
        cout << "9. Сортировка по убыванию\n";
        cout << "10. Вывести очередь\n";
        cout << "11. Удалить всю очередь\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введите число: ";
            cin >> x;
            addFirst(x);
            break;

        case 2:
            cout << "Введите число: ";
            cin >> x;
            addLast(x);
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
            cout << "Очередь удалена\n";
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
