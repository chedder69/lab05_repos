#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "Search.h"

int SearchPatterns(const char* fileName)
{
    FILE* f;

    int ch;
    int prev1 = EOF;
    int prev2 = EOF;

    int found = 0;

    // Відкриття існуючого текстового файлу
    f = fopen(fileName, "r");

    if (f == NULL)
        return -1;

    // Послідовне зчитування символів
    while ((ch = fgetc(f)) != EOF)
    {
        // Перевірка послідовності OGO або AGA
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
    if (ferror(f))
        found = -1;

    // Закриття файлу
    if (fclose(f) != 0)
        found = -1;

    return found;
}