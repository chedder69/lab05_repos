#pragma once
#include <string>

using namespace std;

enum Speciality { KN, IN, ME, FI, TN };

inline string SpecialityName(Speciality speciality)
{
    switch (speciality)
    {
    case KN: return "Computer Science";
    case IN: return "Informatics";
    case ME: return "Mathematics and Economics";
    case FI: return "Physics and Informatics";
    case TN: return "Labour Education";
    default: return "Unknown";
    }
}

struct Student
{
    string surname;
    int course;
    Speciality speciality;
    int physics;
    int mathematics;

    union
    {
        int programming;
        int numericalMethods;
        int pedagogy;
    };
};

// Порівняння студентів за трьома ключами
inline bool ComesAfter(const Student& a, const Student& b)
{
    if (a.physics != b.physics)
        return a.physics > b.physics;

    string nameA = SpecialityName(a.speciality);
    string nameB = SpecialityName(b.speciality);

    if (nameA != nameB)
        return nameA > nameB;

    return a.surname > b.surname;
}

// Фізичне впорядкування методом бульбашки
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

// Індексне впорядкування методом вставки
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