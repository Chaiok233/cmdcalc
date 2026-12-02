#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int main(int argc, char *argv[])
{
    //Объявление различный переменных
    int count_key = 0;
    int key_pos = -1;
    int *Results;
    char *Text;
    int Right, Left;
    char Operator;
    //Проверка количества введённых аргументов
    if (argc < 6)
    {
        printf("\nERROR: Необходимое количество введённых аргументов - 6\n");
        return -1;
    }
    //Проверка ключа -k
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-k") == 0)
        {
            key_pos = i;
            count_key += 1;
        }
    }
    if (count_key != 1 || key_pos + 1 >= argc)
    {
        printf("\nERROR: Введён неправильный формать ключа -k\n");
        return -1;
    }
    //Проверка коректности количества введённых выражений
    if ((key_pos - 1) <= 0 || (key_pos - 1) % 3 != 0)
    {
        printf("\nERROR: Ошибка количества введённых аргументов\n");
        return -1;
    }
    
    int ArgCount = (key_pos - 1) / 3;
    int key = atoi(argv[key_pos + 1]);
    //Выделение памяти
    Results = malloc(ArgCount * sizeof(int));
    Text = malloc((ArgCount + 1) * sizeof(char));

    if (Results == NULL || Text == NULL)
    {
        printf("\nERROR: Ошибка выделения памяти\n");
        free(Results);
        free(Text);
        return -1;
    }
    //Перебор всех выражений
    for (int j = 0; j < ArgCount; j++)
    {
        Right = atoi(argv[3 + j * 3]);
        Operator = argv[2 + j * 3][0];
        Left = atoi(argv[1 + j * 3]);

        if (strlen(argv[2 + j * 3]) != 1)
        {
            printf("\nERROR: Ошибка оператора\n");
            free(Results);
            free(Text);
            return -1;
        }
        //printf("DEBUG: j=%d, Left=%d, Op='%c', Right=%d\n", j, Left, Operator, Right);
        if (Calculate(Left, Operator, Right, &Results[j]) != 1)
        {
            printf("\nERROR: Ошибка вычисления\n");
            free(Results);
            free(Text);
            return -1;
        }
    }
    //Вывод ответов
    for (int i = 0; i < ArgCount; i++)
    {
        printf("Ответ №%d: %d\n", i + 1, Results[i]);
    }
    //Дешифровка
    DecodeResults(Results, ArgCount, key, Text);
    //Вывод полученного ответа
    printf("Результирующая строка: %s\n", Text);
    //Освобождение памяти
    free(Results);
    free(Text);

    return 0;
}
