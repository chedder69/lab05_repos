#include <iostream>
#include <iomanip>
#include "Student.h"

using namespace std;

bool Create(Student* p, const int N);
void Print(const Student* p, const int N);

int main()
{
    int N;

    cout << "Enter number of students: ";

    if (!(cin >> N) || N <= 0)
    {
        cout << "Invalid number of students!" << endl;
        return 1;
    }

    Student* p = new Student[N];

    if (!Create(p, N))
    {
        cout << "Invalid student data!" << endl;
        delete[] p;
        return 1;
    }

    Print(p, N);

    // Підзавдання 1
    int count[3];

    CountSatisfactory(p, N, count);

    cout << "\nNumber of satisfactory grades (3):" << endl;
    cout << "Physics: " << count[0] << endl;
    cout << "Mathematics: " << count[1] << endl;
    cout << "Informatics: " << count[2] << endl;

    // Підзавдання 2
    int* indexes = new int[N];

    int k = LineSearch(p, N, indexes);

    cout << "\nStudents with grades 4 or 5 "
        << "in both physics and mathematics:" << endl;

    if (k == 0)
        cout << "No students found." << endl;
    else
    {
        for (int i = 0; i < k; i++)
            cout << p[indexes[i]].surname << endl;
    }

    delete[] indexes;
    delete[] p;

    return 0;
}

// Формування масиву студентів
bool Create(Student* p, const int N)
{
    int speciality;

    for (int i = 0; i < N; i++)
    {
        cout << "\nStudent #" << i + 1 << endl;

        cout << "Surname: ";
        if (!getline(cin >> ws, p[i].surname) ||
            p[i].surname.empty())
            return false;

        cout << "Course: ";
        if (!(cin >> p[i].course) || p[i].course <= 0)
            return false;

        cout << "Speciality (0-KN, 1-IN, "
            << "2-ME, 3-FI, 4-TN): ";

        if (!(cin >> speciality) ||
            speciality < 0 || speciality > 4)
            return false;

        p[i].speciality = (Speciality)speciality;

        cout << "Physics (2-5): ";
        if (!(cin >> p[i].physics) ||
            p[i].physics < 2 || p[i].physics > 5)
            return false;

        cout << "Mathematics (2-5): ";
        if (!(cin >> p[i].mathematics) ||
            p[i].mathematics < 2 || p[i].mathematics > 5)
            return false;

        cout << "Informatics (2-5): ";
        if (!(cin >> p[i].informatics) ||
            p[i].informatics < 2 || p[i].informatics > 5)
            return false;
    }

    return true;
}

// Виведення таблиці студентів
void Print(const Student* p, const int N)
{
    const char* specialityCode[] =
    {
        "KN", "IN", "ME", "FI", "TN"
    };

    cout << "\nSTUDENT LIST" << endl;
    cout << string(75, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(18) << "Surname"
        << setw(9) << "Course"
        << setw(12) << "Speciality"
        << setw(10) << "Physics"
        << setw(12) << "Mathematics"
        << setw(12) << "Informatics"
        << endl;

    cout << string(75, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        cout << left
            << setw(5) << i + 1
            << setw(18) << p[i].surname
            << setw(9) << p[i].course
            << setw(12) << specialityCode[p[i].speciality]
            << setw(10) << p[i].physics
            << setw(12) << p[i].mathematics
            << setw(12) << p[i].informatics
            << endl;
    }

    cout << string(75, '=') << endl;
}