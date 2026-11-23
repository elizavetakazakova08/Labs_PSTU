#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;
const int N = 5;
vector<int> A, B, C; // три стержня
// Счетчик ходов
int step = 0;
// Получение нужного стержня
vector<int>& getRod(int number)
{
    if (number == 1) return A;
    if (number == 2) return B;
    return C;
}
// Вывод одного диска
void printDisk(int disk)
{
    const int width = 13;

    if (disk == 0)
    {
        cout << setw(width) << "|";
        return;
    }

    int diskWidth = disk * 2 + 1;

    string shape(diskWidth, '=');
    shape[diskWidth / 2] = char('0' + disk);

    int left = (width - diskWidth) / 2;
    int right = width - diskWidth - left;

    cout << string(left, ' ')
         << shape
         << string(right, ' ');
}

// Вывод всех стержней
void printTowers()
{
    cout << "\n";

    cout << setw(13) << "A"
         << setw(13) << "B"
         << setw(13) << "C" << endl;

    // Вывод дисков сверху вниз
    for (int level = N; level >= 1; level--)
    {
        for (int rod = 1; rod <= 3; rod++)
        {
            vector<int>& current = getRod(rod);

            if (current.size() >= level)
            {
                printDisk(current[level - 1]);
            }
            else
            {
                printDisk(0);
            }
        }

        cout << endl;
    }

    cout << string(39, '-') << endl;
}

// Перемещение одного диска
void moveDisk(int start, int point)
{
    vector<int>& from = getRod(start);
    vector<int>& to = getRod(point);

    // Берем верхний диск
    int disk = from.back();

    // Удаляем его с исходного стержня
    from.pop_back();

    // Помещаем на конечный стержень
    to.push_back(disk);

    step++;

    cout << "\nХод " << step << ": "
         << start << " -> " << point
         << " (диск " << disk << ")" << endl;

    // Вывод нового состояния
    printTowers();
}

// Рекурсивная функция Ханойской башни
void han(int n, int start, int point, int temp)
{
    if (n <= 0)
        return;

    // Перемещаем n-1 дисков на вспомогательный стержень
    han(n - 1, start, temp, point);

    // Перемещаем самый большой диск
    moveDisk(start, point);

    // Перемещаем n-1 дисков на конечный стержень
    han(n - 1, temp, point, start);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    // Расположение дисков в начале
    for (int i = N; i >= 1; i--)
    {
        A.push_back(i);
    }

    cout << "Ханойская башня (5 дисков)" << endl;
    cout << "Начальное положение:" << endl;

    printTowers();

    // Перемещение с первого стержня на третий
    han(N, 1, 3, 2);

    cout << "\nВсе диски перемещены!" << endl;
    cout << "Минимальное количество ходов: " << step << endl;

    return 0;
}