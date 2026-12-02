#include <fstream>
#include "Search.h"

using namespace std;

int SearchPatterns(const char* fileName)
{
    // Відкриття текстового файлу
    ifstream f(fileName);

    if (!f)
        return -1;

    char ch;
    char prev1 = '\0';
    char prev2 = '\0';

    int found = 0;

    // Послідовне зчитування символів
    while (f.get(ch))
    {
        // Перевірка трійок OGO або AGA
        if ((prev2 == 'O' && prev1 == 'G' && ch == 'O') ||
            (prev2 == 'A' && prev1 == 'G' && ch == 'A'))
        {
            found = 1;
            break;
        }

        // Збереження попередніх символів
        prev2 = prev1;
        prev1 = ch;
    }

    // Перевірка помилки читання
    if (f.bad() || (f.fail() && !f.eof()))
        found = -1;

    // Очищення стану потоку
    f.clear();

    // Закриття файлу
    f.close();

    if (f.fail())
        return -1;

    return found;
}