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
    cin >> N;

    if (!cin || N <= 0)
    {
        cout << "Invalid input!" << endl;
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
    int count[5];

    CountSatisfactory(p, N, count);

    cout << "Number of satisfactory grades:" << endl;
    cout << "Physics: " << count[0] << endl;
    cout << "Mathematics: " << count[1] << endl;
    cout << "Programming: " << count[2] << endl;
    cout << "Numerical methods: " << count[3] << endl;
    cout << "Pedagogy: " << count[4] << endl;

    // Підзавдання 2
    int* indexes = new int[N];

    int k = LineSearch(p, N, indexes);

    cout << endl;
    cout << "Students with grades 4 or 5 "
        << "in physics and mathematics:" << endl;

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
    int grade;

    for (int i = 0; i < N; i++)
    {
        cout << endl;
        cout << "Student #" << i + 1 << endl;

        cout << "Surname: ";
        getline(cin >> ws, p[i].surname);

        cout << "Course: ";
        cin >> p[i].course;

        cout << "Speciality (0 - KN, 1 - IN, "
            << "2 - ME, 3 - FI, 4 - TN): ";
        cin >> speciality;

        if (!cin || speciality < 0 || speciality > 4 || p[i].course <= 0)
            return false;

        p[i].speciality = (Speciality)speciality;

        cout << "Physics: ";
        cin >> p[i].physics;

        cout << "Mathematics: ";
        cin >> p[i].mathematics;

        if (!cin ||
            p[i].physics < 2 ||
            p[i].physics > 5 ||
            p[i].mathematics < 2 ||
            p[i].mathematics > 5)
            return false;

        switch (p[i].speciality)
        {
        case KN:
            cout << "Programming: ";
            break;

        case IN:
            cout << "Numerical methods: ";
            break;

        case ME:
        case FI:
        case TN:
            cout << "Pedagogy: ";
            break;
        }

        cin >> grade;

        if (!cin || grade < 2 || grade > 5)
            return false;

        switch (p[i].speciality)
        {
        case KN:
            p[i].programming = grade;
            break;

        case IN:
            p[i].numericalMethods = grade;
            break;

        case ME:
        case FI:
        case TN:
            p[i].pedagogy = grade;
            break;
        }
    }

    return true;
}

// Виведення масиву у вигляді таблиці
void Print(const Student* p, const int N)
{
    const string specialityStr[] =
    {
        "KN", "IN", "ME", "FI", "TN"
    };

    cout << endl;
    cout << "LIST OF STUDENTS" << endl;
    cout << string(100, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(8) << "Course"
        << setw(12) << "Speciality"
        << setw(9) << "Physics"
        << setw(12) << "Mathematics"
        << setw(13) << "Programming"
        << setw(14) << "Num. methods"
        << setw(12) << "Pedagogy"
        << endl;

    cout << string(100, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        cout << left
            << setw(5) << i + 1
            << setw(15) << p[i].surname
            << setw(8) << p[i].course
            << setw(12)
            << specialityStr[p[i].speciality]
            << setw(9) << p[i].physics
            << setw(12) << p[i].mathematics;
        switch (p[i].speciality)
        {
        case KN:
            cout << setw(13) << p[i].programming
                << setw(14) << ""
                << setw(12) << "";
            break;

        case IN:
            cout << setw(13) << ""
                << setw(14) << p[i].numericalMethods
                << setw(12) << "";
            break;

        case ME:
        case FI:
        case TN:
            cout << setw(13) << ""
                << setw(14) << ""
                << setw(12) << p[i].pedagogy;
            break;
        }

        cout << endl;
    }

    cout << string(100, '=') << endl;
    cout << endl;
}