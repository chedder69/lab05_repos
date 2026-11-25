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
    int informatics;
};

// Підзавдання 1.
// Підрахунок кількості оцінок "3".
inline void CountSatisfactory(
    const Student* p, const int N, int* count)
{
    for (int i = 0; i < 3; i++)
        count[i] = 0;

    for (int i = 0; i < N; i++)
    {
        if (p[i].physics == 3)
            count[0]++;

        if (p[i].mathematics == 3)
            count[1]++;

        if (p[i].informatics == 3)
            count[2]++;
    }
}

// Підзавдання 2.
// Пошук студентів з оцінками 4 або 5
// одночасно з фізики та математики.
inline int LineSearch(
    const Student* p, const int N, int* indexes)
{
    int k = 0;

    for (int i = 0; i < N; i++)
    {
        if ((p[i].physics == 4 || p[i].physics == 5) &&
            (p[i].mathematics == 4 ||
                p[i].mathematics == 5))
        {
            indexes[k] = i;
            k++;
        }
    }

    return k;
}