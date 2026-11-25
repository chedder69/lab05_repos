#pragma once
#include <string>

using namespace std;

enum Speciality { KN, IN, ME, FI, TN };

// Порядок спеціальностей за українським алфавітом:
// IN - Інформатика
// KN - Комп'ютерні науки
// ME - Математика та економіка
// TN - Трудове навчання
// FI - Фізика та інформатика

inline int SpecialityOrder(Speciality speciality)
{
    switch (speciality)
    {
    case IN: return 0;
    case KN: return 1;
    case ME: return 2;
    case TN: return 3;
    case FI: return 4;
    default: return 5;
    }
}

inline const char* SpecialityCode(Speciality speciality)
{
    switch (speciality)
    {
    case KN: return "KN";
    case IN: return "IN";
    case ME: return "ME";
    case FI: return "FI";
    case TN: return "TN";
    default: return "?";
    }
}

struct Student
{
    string surname;
    int course;
    Speciality speciality;
    int physics;
    int mathematics;
    int informatics;
};

// Порівняння за трьома ключами
inline bool ComesAfter(const Student& a, const Student& b)
{
    // Перший ключ - оцінка з фізики
    if (a.physics != b.physics)
        return a.physics > b.physics;

    // Другий ключ - назва спеціальності
    if (SpecialityOrder(a.speciality) !=
        SpecialityOrder(b.speciality))
        return SpecialityOrder(a.speciality) >
        SpecialityOrder(b.speciality);

    // Третій ключ - прізвище
    return a.surname > b.surname;
}

// Підзавдання 1.
// Фізичне сортування методом бульбашки
inline void Sort(Student* p, const int N)
{
    Student tmp;

    for (int i0 = 0; i0 < N - 1; i0++)
    {
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            if (ComesAfter(p[i1], p[i1 + 1]))
            {
                tmp = p[i1];
                p[i1] = p[i1 + 1];
                p[i1 + 1] = tmp;
            }
        }
    }
}

// Підзавдання 2.
// Індексне сортування методом вставки
inline int* IndexSort(const Student* p, const int N)
{
    int* I = new int[N];

    for (int i = 0; i < N; i++)
        I[i] = i;

    int i, j, value;

    for (i = 1; i < N; i++)
    {
        value = I[i];

        for (j = i - 1;
            j >= 0 && ComesAfter(p[I[j]], p[value]);
            j--)
        {
            I[j + 1] = I[j];
        }

        I[j + 1] = value;
    }

    return I;
}