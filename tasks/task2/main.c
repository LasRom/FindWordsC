#include <stdio.h>      // Подключаем стандартные функции ввода и вывода.
#include <ctype.h>      // Подключаем функции проверки и преобразования символов.
#include <string.h>     // Подключаем функции сравнения и копирования строк.
#include "../../include/path_utils.h" 

#define MAX_WORDS 3000 
#define LEN 31 
#define N 9 

typedef struct key
{
    char word[LEN];  
    int count; 
} KEY; 

int ReadWordsFromFile(const char fileName[], char token[][LEN]) 
{ 
    FILE *file = fopen(fileName, "r"); 
    int count = 0; 

    printf("Read from file %s:\n", fileName); 
    if (file == NULL) 
    { 
        printf("Open file failed!\n"); 
        return 0; 
    } 

    while (count < MAX_WORDS && fscanf(file, "%30s", token[count]) == 1)  
    { 
        if (strcmp(token[count], "end") == 0) 
        { 
            break;
        } 

        count++; 
    } 

    fclose(file); 
    return count; 
} 

void PreprocessText(char token[][LEN], int n)
{ 
    int i = 0; 

    for (i = 0; i < n; i++)
    { 
        int length = 0; 

        if (isupper((unsigned char)token[i][0]))
        {
            token[i][0] = (char)tolower((unsigned char)token[i][0]);
        }

        length = (int)strlen(token[i]);
        while (length > 0 && ispunct((unsigned char)token[i][length - 1]))
        {
            token[i][length - 1] = '\0';
            length--;
        }
    } 
} 

int LinearSearch(KEY keywords[], char s[], int n)       
{ 
    int i = 0; 

    for (i = 0; i < n; i++)                                    // Проверяем все ключевые слова по очереди.
    { 
        if (strcmp(keywords[i].word, s) == 0)                  // Сравниваем текущее ключевое слово с искомым словом.
        { 
            return i;                                          // Возвращаем индекс найденного ключевого слова.
        }
    }

    return -1;
}

int IsKeyword(char s[], KEY keywords[], int n)                 // Объявляем функцию-проверку, является ли слово ключевым.
{ 
    return LinearSearch(keywords, s, n);                       // Повторно используем линейный поиск и сразу возвращаем его результат.
} 

void CountKeywords(char s[][LEN], int m, KEY keywords[], int n)  // Объявляем функцию подсчета частоты ключевых слов.
{
    int i = 0;

    for (i = 0; i < n; i++)                                       // Сбрасываем все счетчики перед подсчетом.
    {
        keywords[i].count = 0;                                    // Обнуляем текущий счетчик ключевого слова.
    }

    for (i = 0; i < m; i++)                                       // Проверяем каждое обработанное слово текста.
    {
        int pos = IsKeyword(s[i], keywords, n);                   // Ищем текущее слово в таблице ключевых слов.

        if (pos != -1)                                            // Проверяем, является ли текущее слово ключевым.
        {
            keywords[pos].count++;                                // Увеличиваем частоту найденного ключевого слова.
        }
    }
}

void WriteToFile(const char fileName[], KEY keywords[], int n)  // Объявляем функцию записи результатов в файл.
{
    FILE *file = fopen(fileName, "w");                          // Открываем целевой файл в режиме записи.
    int i = 0;

    printf("Write to file %s:\n", fileName);
    if (file == NULL)                                           // Проверяем, удалось ли открыть выходной файл.
    { 
        printf("Open file failed!\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        fprintf(file, "%-12s %d\n", keywords[i].word, keywords[i].count);  // Сохраняем одну строку результата в форматированном виде.
    }

    fclose(file);                                               // Закрываем файл результатов после записи.
    printf("Write finished!\n");
}

int main(void)
{ 
    char inputFile[PATH_SIZE] = {0};                            // Храним найденный путь к исходному текстовому файлу.
    char outputFile[PATH_SIZE] = {0};                           // Храним найденный путь к выходному файлу задачи 2.
    char token[MAX_WORDS][LEN] = {{0}};                         // Создаем двумерный массив для слов.
    int nWords = 0;                                             // Храним количество считанных слов в тексте.
    KEY keywords[N] = {                                         // Создаем жестко заданную таблицу ключевых слов для задачи 2.
        {"development", 0},                                     
        {"education", 0},                                       
        {"knowledge", 0},                                      
        {"science", 0},
        {"strategy", 0}, 
        {"students", 0},
        {"talent", 0}, 
        {"technology", 0},
        {"we", 0} 
    }; 

    ResolveInputPath("data/file.txt", inputFile, sizeof(inputFile));            // Определяем путь к текстовому файлу для запуска из корня или из bin.
    ResolveOutputPath("out/task2_result.txt", outputFile, sizeof(outputFile));  // Определяем путь к файлу результатов для запуска из корня или из bin.
    
    nWords = ReadWordsFromFile(inputFile, token);               // Шаг 1: считываем все слова из исходного файла.
    PreprocessText(token, nWords);                              // Шаг 2: предварительно обрабатываем все считанные слова.
    
    printf("Words Read finished!\n");
    
    CountKeywords(token, nWords, keywords, N);                  // Шаг 3: подсчитываем частоты ключевых слов линейным поиском.
    WriteToFile(outputFile, keywords, N);                       // Шаг 4: сохраняем результаты подсчета в текстовый файл.

    return 0;
}
