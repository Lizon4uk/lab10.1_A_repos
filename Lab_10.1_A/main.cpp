#include "pch.h"
#include <iostream>
#include <Windows.h>
#include "functions.h"
using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int N;
    cout << u8"Введіть кількість студентів: ";
    cin >> N;

    Student* s = new Student[N];

    int menuItem;

    do
    {
        cout << u8"\nМеню:\n";
        cout << u8"[1] – Ввести дані\n";
        cout << u8"[2] – Вивести таблицю\n";
        cout << u8"[3] – Кількість студентів зі середнім балом < 4\n";
        cout << u8"[4] – Предмет з найменшим середнім балом\n";
        cout << u8"[0] – Вихід\n";
        cout << u8"Ваш вибір: ";
        cin >> menuItem;
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Create(s, N);
            break;

        case 2:
            Print(s, N);
            break;

        case 3:
        {
            int k = CountLowerThan4(s, N);
            cout << u8"Кількість студентів зі середнім балом меншим 4: " << k << endl;
            break;
        }

        case 4:
        {
            int subj = FindWorstSubject(s, N);
            cout << u8"Предмет з найменшим середнім балом: ";
            if (subj == 0) cout << u8"Фізика\n";
            else if (subj == 1) cout << u8"Математика\n";
            else cout << u8"Інформатика\n";
            break;
        }

        case 0:
            break;

        default:
            cout << u8"Невірний пункт меню!\n";
        }

    } while (menuItem != 0);

    delete[] s;
    return 0;
}