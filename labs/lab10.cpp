
#include <iostream>
using namespace std;

// Создание и заполнение динамического массива
int* createArray(int size)
{
    int* arr = new int[size];

    cout << "Введите элементы массива: ";
    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }

    return arr;
}

// Вывод массива
void printArray(int* arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Удаление элемента с заданным номером
int* deleteElement(int* arr, int& size, int number)
{
    if (number < 1 || number > size)
    {
        cout << "Неверный номер элемента!" << endl;
        return arr;
    }

    int* newArr = new int[size - 1];

    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != number - 1)
        {
            newArr[j] = arr[i];
            j++;
        }
    }

    delete[] arr;
    size--;

    return newArr;
}

// Добавление элемента с заданным номером
int* insertElement(int* arr, int& size, int number, int value)
{
    if (number < 1 || number > size + 1)
    {
        cout << "Неверный номер элемента!" << endl;
        return arr;
    }

    int* newArr = new int[size + 1];

    for (int i = 0, j = 0; i < size + 1; i++)
    {
        if (i == number - 1)
        {
            newArr[i] = value;
        }
        else
        {
            newArr[i] = arr[j];
            j++;
        }
    }

    delete[] arr;
    size++;

    return newArr;
}

// Освобождение динамической памяти
void deleteArray(int* arr)
{
    delete[] arr;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    int* arr = createArray(size);

    cout << "Исходный массив: ";
    printArray(arr, size);

    int number;
    cout << "Введите номер элемента для удаления: ";
    cin >> number;

    arr = deleteElement(arr, size, number);

    cout << "Массив после удаления: ";
    printArray(arr, size);

    int insertNumber, value;
    cout << "Введите номер для добавления элемента: ";
    cin >> insertNumber;

    cout << "Введите значение нового элемента: ";
    cin >> value;

    arr = insertElement(arr, size, insertNumber, value);

    cout << "Массив после добавления: ";
    printArray(arr, size);

    deleteArray(arr);

    return 0;
}
