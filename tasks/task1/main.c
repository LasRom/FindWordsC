#include <stdio.h>      // Подключаем стандартные функции ввода и вывода.
#include <ctype.h>      // Подключаем функции проверки и преобразования символов.
#include <string.h>     // Подключаем функции обработки строк.
#include "../../include/path_utils.h"  // Подключаем вспомогательные функции для поиска файлов проекта из разных рабочих папок.

#define MAX_WORDS 3000  // Ограничиваем максимальное количество слов по условию задания.
#define LEN 31          // Отводим 30 символов под слово и 1 символ под завершающий нуль.

int ReadWordsFromFile(const char fileName[], char token[][LEN])
{
    FILE *file = fopen(fileName, "r");                           // Открываем исходный текстовый файл в режиме только для чтения.
    int count = 0;                                               // Храним количество успешно считанных слов.

    printf("Read from file %s:\n", fileName);
    if (file == NULL)                                            // Проверяем, удалось ли открыть файл.
    {                                                            // Переходим в ветку обработки ошибки.
        printf("Open file failed!\n");
        return 0;                                                // Возвращаем 0, потому что слова не были считаны.
    }                             

    while (count < MAX_WORDS && fscanf(file, "%30s", token[count]) == 1)  // Считываем по одному слову, пока не закончится файл или место в массиве.
    {
        if (strcmp(token[count], "end") == 0)                              // Проверяем, не встретили ли мы маркер конца текста.
        {
            break;
        }

        count++;                                                           // Увеличиваем число успешно считанных слов.
    }                                                                      

    fclose(file);
    return count;
}

void PreprocessText(char token[][LEN], int n)
{
    int i = 0;

    for (i = 0; i < n; i++)                                    // Обрабатываем слова по одному.
    {
        int length = 0;                                        // Храним длину текущего слова.

        if (isupper((unsigned char)token[i][0]))               // Проверяем, является ли первый символ заглавной буквой.
        {
            token[i][0] = (char)tolower((unsigned char)token[i][0]);  // Преобразуем первую букву в строчную.
        }

        length = (int)strlen(token[i]);                        // Вычисляем длину текущего слова.
        while (length > 0 && ispunct((unsigned char)token[i][length - 1]))  // Удаляем все знаки препинания в конце слова.
        {
            token[i][length - 1] = '\0';                                     // Заменяем знак препинания на завершающий нуль.
            length--;                                                        // Сдвигаемся влево и проверяем новый последний символ.
        }
    }
}

void PrintWords(char token[][LEN], int n) 
{
    int i = 0;

    for (i = 0; i < n; i++)
    {
        printf("%s ", token[i]);
    }

    printf("\n");
}

int main(void)
{
    char inputFile[PATH_SIZE] = {0};
    char token[MAX_WORDS][LEN] = {{0}};
    int n = 0;

    ResolveInputPath("data/file.txt", inputFile, sizeof(inputFile));  // Определяем путь к текстовому файлу для запуска из корня или из bin.
    n = ReadWordsFromFile(inputFile, token);                   // Шаг 1: считываем все слова из исходного файла.
    PreprocessText(token, n);                                  // Шаг 2: предварительно обрабатываем все считанные слова.
    printf("Words Read finished!\n");
    PrintWords(token, n);                                      // Шаг 3: выводим обработанный текст на экран.

    return 0;                                                  // Возвращаем системе код успешного завершения.
}
