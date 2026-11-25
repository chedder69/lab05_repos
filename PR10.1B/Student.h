#pragma once
#include <string>

using namespace std;

enum Speciality { KN, IN, ME, FI, TN };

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

// Підзавдання 1: підрахунок оцінок "3"
inline void CountSatisfactory(const Student* p,
    const int N, int* count)
{
    for (int i = 0; i < 5; i++)
        count[i] = 0;

    for (int i = 0; i < N; i++)
    {
        if (p[i].physics == 3)
            count[0]++;

        if (p[i].mathematics == 3)
            count[1]++;

        switch (p[i].speciality)
        {
        case KN:
            if (p[i].programming == 3)
                count[2]++;
            break;

        case IN:
            if (p[i].numericalMethods == 3)
                count[3]++;
            break;

        case ME:
        case FI:
        case TN:
            if (p[i].pedagogy == 3)
                count[4]++;
            break;
        }
    }
}

// Підзавдання 2: послідовний пошук
inline int LineSearch(const Student* p,
    const int N, int* indexes)
{
    int k = 0;

    for (int i = 0; i < N; i++)
    {
        if ((p[i].physics == 4 ||
            p[i].physics == 5) &&
            (p[i].mathematics == 4 ||
                p[i].mathematics == 5))
        {
            indexes[k] = i;
            k++;
        }
    }

    return k;
}