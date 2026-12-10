#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

void CreateBIN(const char* fname);
void PrintBIN(const char* fname);
int ProcessBIN(const char* fname, const char* gname);

int main()
{
    char fname[100], gname[100];

    cout << "Enter file name 1: ";
    cin.getline(fname, 100);

    cout << "Enter file name 2: ";
    cin.getline(gname, 100);

    if (strcmp(fname, gname) == 0)
    {
        cout << "File names must be different!" << endl;
        return 1;
    }

    CreateBIN(fname);

    cout << "First file: ";
    PrintBIN(fname);

    if (ProcessBIN(fname, gname) < 0)
    {
        cout << "File processing error!" << endl;
        return 1;
    }

    cout << "Result: ";
    PrintBIN(gname);

    return 0;
}

// Створення бінарного файлу
void CreateBIN(const char* fname)
{
    ofstream f(fname, ios::binary);

    if (!f)
        return;

    char c;

    cout << "Enter symbols: ";

    while (cin.get(c) && c != '\n')
        f.write((char*)&c, sizeof(c));
}

// Виведення вмісту файлу
void PrintBIN(const char* fname)
{
    ifstream f(fname, ios::binary);

    if (!f)
        return;

    char c;

    while (f.read((char*)&c, sizeof(c)))
        cout << c;

    cout << endl;
}

// Опрацювання бінарного файлу
int ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);

    if (!f)
        return -1;

    ofstream g(gname, ios::binary);

    if (!g)
        return -1;

    char prev, curr;
    int k = 0;

    if (f.read((char*)&prev, sizeof(prev)))
    {
        while (f.read((char*)&curr, sizeof(curr)))
        {
            if (curr >= '0' && curr <= '9')
            {
                g.write((char*)&prev, sizeof(prev));
                k++;
            }

            prev = curr;
        }
    }

    return k;
}