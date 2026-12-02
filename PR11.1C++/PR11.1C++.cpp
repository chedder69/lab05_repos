#include <iostream>
#include <string>
#include "Search.h"

using namespace std;

int main()
{
    string fileName;

    // Введення назви текстового файлу
    cout << "Enter text file name: ";

    if (!getline(cin, fileName) || fileName.empty())
    {
        cerr << "Invalid file name!\n";
        return 1;
    }

    // Виклик функції пошуку
    int result = SearchPatterns(fileName.c_str());

    // Виведення результату
    if (result == 1)
    {
        cout << "Pattern OGO or AGA was found!\n";
    }
    else if (result == 0)
    {
        cout << "Pattern OGO or AGA was not found!\n";
    }
    else
    {
        cerr << "File error! Cannot process the file.\n";
        return 1;
    }

    return 0;
}