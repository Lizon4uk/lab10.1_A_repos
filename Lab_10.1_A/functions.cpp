#include "pch.h"
#include "functions.h"
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <string>

using namespace std;

// Масив строкових позначень спеціальностей
string specStr[3] = { u8"ІК", u8"РІ", u8"МН" };

// Функція рахує кількість видимих символів у UTF-8 строці (ігнорує байти продовження)
int VisibleLength(const string& s) {
    int len = 0;
    for (size_t i = 0; i < s.length(); i++) {
        if ((s[i] & 0xC0) != 0x80) len++;
    }
    return len;
}

void Create(Student* s, const int N)
{
    int ispec;
    for (int i = 0; i < N; i++)
    {
        cout << u8"Студент №" << i + 1 << ":\n";

        cin.get();
        cin.sync();

        cout << u8"   Прізвище: ";
        getline(cin, s[i].prizv);

        cout << u8"   Курс (1–6): ";
        cin >> s[i].kurs;

        cout << u8"   Спеціальність (0-ІК, 1-РІ, 2-МН): ";
        cin >> ispec;
        // Захист від введення неправильного числа
        if (ispec < 0 || ispec > 2) ispec = 0;
        s[i].spec = (Spec)ispec;

        cout << u8"   Оцінка з фізики: ";
        cin >> s[i].fiz;

        cout << u8"   Оцінка з математики: ";
        cin >> s[i].mat;

        cout << u8"   Оцінка з інформатики: ";
        cin >> s[i].inf;

        cout << endl;
    }
}

void Print(Student* s, const int N)
{
    cout << u8"=========================================================================\n";
    cout << u8"| № |    Прізвище    | Курс | Спец. | Фізика | Математика | Інформатика |\n";
    cout << u8"-------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++)
    {
        // 1. Рахуємо різницю між байтами та реальними буквами для прізвища
        int padName = static_cast<int>(s[i].prizv.length()) - VisibleLength(s[i].prizv);

        // 2. Рахуємо різницю для назви спеціальності (вона теж кирилицею)
        int padSpec = static_cast<int>(specStr[s[i].spec].length()) - VisibleLength(specStr[s[i].spec]);

        cout << "| " << setw(1) << i + 1
            // Додаємо padName до ширини 14. Це компенсує "приховані" байти кирилиці.
            << " | " << setw(14 + padName) << left << s[i].prizv
            << " | " << setw(4) << left << s[i].kurs
            // Додаємо padSpec до ширини 7.
            << " | " << setw(7 + padSpec - 2) << left << specStr[s[i].spec]
            << " | " << setw(6) << s[i].fiz
            << " | " << setw(10) << s[i].mat
            << " | " << setw(11) << s[i].inf
            << " |\n";
    }
    cout << u8"=========================================================================\n";
}

int CountLowerThan4(Student* s, const int N)
{
    int k = 0;

    for (int i = 0; i < N; i++)
    {
        double avg = (s[i].fiz + s[i].mat + s[i].inf) / 3.0;
        if (avg < 4)
            k++;
    }
    return k;
}

int FindWorstSubject(Student* s, const int N)
{
    double sumF = 0, sumM = 0, sumI = 0;

    for (int i = 0; i < N; i++)
    {
        sumF += s[i].fiz;
        sumM += s[i].mat;
        sumI += s[i].inf;
    }

    double avgF = sumF / N;
    double avgM = sumM / N;
    double avgI = sumI / N;

    if (avgF <= avgM && avgF <= avgI) return 0;   // Фізика
    if (avgM <= avgF && avgM <= avgI) return 1;   // Математика
    return 2;                                     // Інформатика
}