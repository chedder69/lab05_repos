#include <iostream>
#include <iomanip>
#include <limits>
#include "Student.h"

using namespace std;

bool Create(Student* p, const int N);
void Print(const Student* p, const int N);
void PrintIndexSorted(const Student* p, const int* I, const int N);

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
        cout << "[2] - Print student data" << endl;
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
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (menuItem)
        {
        case 1:
        {
            if (p != nullptr)
            {
                delete[] p;
                p = nullptr;
            }

            cout << "Enter number of students: ";

            if (!(cin >> N) || N <= 0)
            {
                cout << "Invalid number of students!" << endl;

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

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
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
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

// Формування масиву структур з об'єднаннями
bool Create(Student* p, const int N)
{
    int speciality;
    int grade;

    for (int i = 0; i < N; i++)
    {
        cout << "\nStudent #" << i + 1 << endl;

        cout << "Surname: ";
        getline(cin >> ws, p[i].surname);

        cout << "Course: ";

        if (!(cin >> p[i].course) || p[i].course <= 0)
            return false;

        cout << "Speciality (0-KN, 1-IN, 2-ME, 3-FI, 4-TN): ";

        if (!(cin >> speciality) ||
            speciality < 0 || speciality > 4)
            return false;

        p[i].speciality = static_cast<Speciality>(speciality);

        cout << "Physics grade (2-5): ";

        if (!(cin >> p[i].physics) ||
            p[i].physics < 2 || p[i].physics > 5)
            return false;

        cout << "Mathematics grade (2-5): ";

        if (!(cin >> p[i].mathematics) ||
            p[i].mathematics < 2 || p[i].mathematics > 5)
            return false;

        switch (p[i].speciality)
        {
        case KN:
            cout << "Programming grade (2-5): ";
            break;
        case IN:
            cout << "Numerical methods grade (2-5): ";
            break;

        case ME:
        case FI:
        case TN:
            cout << "Pedagogy grade (2-5): ";
            break;
        }

        if (!(cin >> grade) || grade < 2 || grade > 5)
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

// Виведення основного масиву
void Print(const Student* p, const int N)
{
    cout << "\nSTUDENT LIST" << endl;
    cout << string(126, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(18) << "Surname"
        << setw(9) << "Course"
        << setw(29) << "Speciality"
        << setw(10) << "Physics"
        << setw(14) << "Mathematics"
        << setw(14) << "Programming"
        << setw(16) << "Num. methods"
        << setw(11) << "Pedagogy" << endl;

    cout << string(126, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        cout << left
            << setw(5) << i + 1
            << setw(18) << p[i].surname
            << setw(9) << p[i].course
            << setw(29) << SpecialityName(p[i].speciality)
            << setw(10) << p[i].physics
            << setw(14) << p[i].mathematics;

        switch (p[i].speciality)
        {
        case KN:
            cout << setw(14) << p[i].programming
                << setw(16) << ""
                << setw(11) << "";
            break;

        case IN:
            cout << setw(14) << ""
                << setw(16) << p[i].numericalMethods
                << setw(11) << "";
            break;

        case ME:
        case FI:
        case TN:
            cout << setw(14) << ""
                << setw(16) << ""
                << setw(11) << p[i].pedagogy;
            break;
        }

        cout << endl;
    }

    cout << string(126, '=') << endl;
}

// Виведення індексно впорядкованого масиву
void PrintIndexSorted(const Student* p, const int* I, const int N)
{
    cout << "\nSTUDENT LIST (INDEX SORTED)" << endl;
    cout << string(126, '=') << endl;

    cout << left
        << setw(5) << "No"
        << setw(18) << "Surname"
        << setw(9) << "Course"
        << setw(29) << "Speciality"
        << setw(10) << "Physics"
        << setw(14) << "Mathematics"
        << setw(14) << "Programming"
        << setw(16) << "Num. methods"
        << setw(11) << "Pedagogy" << endl;

    cout << string(126, '-') << endl;

    for (int i = 0; i < N; i++)
    {
        const Student& s = p[I[i]];

        cout << left
            << setw(5) << i + 1
            << setw(18) << s.surname
            << setw(9) << s.course
            << setw(29) << SpecialityName(s.speciality)
            << setw(10) << s.physics
            << setw(14) << s.mathematics;

        switch (s.speciality)
        {
        case KN:
            cout << setw(14) << s.programming
                << setw(16) << ""
                << setw(11) << "";
            break;

        case IN:
            cout << setw(14) << ""
                << setw(16) << s.numericalMethods
                << setw(11) << "";
            break;

        case ME:
        case FI:
        case TN:
            cout << setw(14) << ""
                << setw(16) << ""
                << setw(11) << s.pedagogy;
            break;
        }

        cout << endl;
    }

    cout << string(126, '=') << endl;
}