#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

void CreateBIN(const char* fname);
void PrintBIN(const char* fname);
int ProcessBIN(const char* fname, const char* gname);

int main()
{
    char fname[100], gname[100];

    printf("Enter file name 1: ");
    scanf("%99s", fname);

    printf("Enter file name 2: ");
    scanf("%99s", gname);

    if (strcmp(fname, gname) == 0)
    {
        printf("File names must be different!\n");
        return 1;
    }

    getchar();

    CreateBIN(fname);

    printf("First file: ");
    PrintBIN(fname);

    if (ProcessBIN(fname, gname) < 0)
    {
        printf("File processing error!\n");
        return 1;
    }

    printf("Result: ");
    PrintBIN(gname);

    return 0;
}

// Створення бінарного файлу
void CreateBIN(const char* fname)
{
    FILE* f = fopen(fname, "wb");

    if (f == NULL)
        return;

    char c;

    printf("Enter symbols: ");

    while (scanf("%c", &c) == 1 && c != '\n')
        fwrite(&c, sizeof(c), 1, f);

    fclose(f);
}

// Виведення вмісту файлу
void PrintBIN(const char* fname)
{
    FILE* f = fopen(fname, "rb");

    if (f == NULL)
        return;

    char c;

    while (fread(&c, sizeof(c), 1, f) == 1)
        printf("%c", c);

    printf("\n");

    fclose(f);
}

// Опрацювання бінарного файлу
int ProcessBIN(const char* fname, const char* gname)
{
    FILE* f = fopen(fname, "rb");

    if (f == NULL)
        return -1;

    FILE* g = fopen(gname, "wb");

    if (g == NULL)
    {
        fclose(f);
        return -1;
    }

    char prev, curr;
    int k = 0;

    if (fread(&prev, sizeof(prev), 1, f) == 1)
    {
        while (fread(&curr, sizeof(curr), 1, f) == 1)
        {
            if (curr >= '0' && curr <= '9')
            {
                fwrite(&prev, sizeof(prev), 1, g);
                k++;
            }

            prev = curr;
        }
    }

    fclose(f);
    fclose(g);

    return k;
}