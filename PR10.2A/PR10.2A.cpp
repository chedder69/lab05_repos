#include <iostream>
#include <iomanip>
#include <limits>
#include "Student.h"

using namespace std;

bool Create(Student* p, const int N);
void Print(const Student* p, const int N);
void PrintIndexSorted(const Student* p,
    const int* I, const int N);

int main()
{
    Student* p = nullptr;

    int N = 0;
    int menuItem = -1;
    bool dataReady = false;

    do
    {
        cout << "\nMENU" << endl;
        cout << "[1] - Enter student data" << endl;
        cout << "[2] - Print original array" << endl;
        cout << "[3] - Physical sorting" << endl;
        cout << "[4] - Index sorting and output" << endl;
        cout << "[0] - Exit" << endl;

        cout << "Select action: ";

        if (!(cin >> menuItem))
        {
            if (cin.eof())
                break;

            cout << "Invalid menu input!" << endl;

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (menuItem)
        {
        case 1:
        {
            delete[] p;
            p = nullptr;

            cout << "Enter number of students: ";

            if (!(cin >> N) || N <= 0)
            {
                cout << "Invalid number of students!" << endl;

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n');

                N = 0;
                dataReady = false;
                break;
            }

            p = new Student[N];

            if (!Create(p, N))
            {
                cout << "Invalid student data!" << endl;

                delete[] p;
                p = nullptr;

                N = 0;
                dataReady = false;

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n');
            }
            else
            {
                dataReady = true;
                cout << "Student data has been entered." << endl;
            }

            break;
        }

        case 2:
            if (dataReady)
                Print(p, N);
            else
                cout << "Enter student data first." << endl;
            break;

        case 3:
            if (dataReady)
            {
                Sort(p, N);

                cout << "Physical sorting completed." << endl;

                Print(p, N);
            }
            else
                cout << "Enter student data first." << endl;
            break;

        case 4:
            if (dataReady)
            {
                int* I = IndexSort(p, N);

                PrintIndexSorted(p, I, N);

                delete[] I;
            }
            else
                cout << "Enter student data first." << endl;
            break;

        case 0:
            break;

        default:
            cout << "Unknown menu item!" << endl;
        }

    } while (menuItem != 0);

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

        cout << "Physics grade (2-5): ";

        if (!(cin >> p[i].physics) ||
            p[i].physics < 2 || p[i].physics > 5)
            return false;

        cout << "Mathematics grade (2-5): ";

        if (!(cin >> p[i].mathematics) ||
            p[i].mathematics < 2 ||
            p[i].mathematics > 5)
            return false;

        cout << "Informatics grade (2-5): ";
        if (!(cin >> p[i].informatics) ||
            p[i].informatics < 2 ||
            p[i].informatics > 5)
            return false;
    }

    return true;
}

// Виведення основного масиву
void Print(const Student* p, const int N)
{
    cout << "\nSTUDENT LIST" << endl;
    cout << string(91, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(18) << "Surname"
        << setw(9) << "Course"
        << setw(12) << "Spec. code"
        << setw(10) << "Physics"
        << setw(12) << "Mathematics"
        << setw(12) << "Informatics"
        << endl;

    cout << string(91, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        cout << left
            << setw(5) << i + 1
            << setw(18) << p[i].surname
            << setw(9) << p[i].course
            << setw(12) << SpecialityCode(p[i].speciality)
            << setw(10) << p[i].physics
            << setw(12) << p[i].mathematics
            << setw(12) << p[i].informatics
            << endl;
    }

    cout << string(91, '=') << endl;
}

// Виведення індексно впорядкованого масиву
void PrintIndexSorted(
    const Student* p, const int* I, const int N)
{
    cout << "\nSTUDENT LIST (INDEX SORTED)" << endl;
    cout << string(91, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(18) << "Surname"
        << setw(9) << "Course"
        << setw(12) << "Spec. code"
        << setw(10) << "Physics"
        << setw(12) << "Mathematics"
        << setw(12) << "Informatics"
        << endl;

    cout << string(91, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        const Student& s = p[I[i]];

        cout << left
            << setw(5) << i + 1
            << setw(18) << s.surname
            << setw(9) << s.course
            << setw(12) << SpecialityCode(s.speciality)
            << setw(10) << s.physics
            << setw(12) << s.mathematics
            << setw(12) << s.informatics
            << endl;
    }

    cout << string(91, '=') << endl;
}