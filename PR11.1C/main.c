#include <stdio.h>
#include <string.h>
#include "Search.h"

int main(void)
{
    char fileName[256];

    int result;

    printf("Enter text file name: ");

    if (fgets(fileName, sizeof(fileName), stdin) == NULL)
    {
        printf("Input error!\n");
        return 1;
    }

    // Видалення символу переходу на новий рядок
    fileName[strcspn(fileName, "\r\n")] = '\0';

    if (fileName[0] == '\0')
    {
        printf("File name cannot be empty!\n");
        return 1;
    }

    // Виклик функції пошуку
    result = SearchPatterns(fileName);

    if (result == 1)
    {
        printf("Pattern OGO or AGA was found!\n");
    }
    else if (result == 0)
    {
        printf("Pattern OGO or AGA was not found!\n");
    }
    else
    {
        printf("File error! Cannot process the file.\n");
        return 1;
    }

    return 0;
}