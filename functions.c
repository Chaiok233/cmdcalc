#include <stdio.h>
#include "functions.h"

//Функция вычисления
int Calculate(int Left, char Operation, int Right, int *Result)
{
    switch (Operation)
    {
        case '+':
            *Result = Left + Right;
            break;
        case '-':
            *Result = Left - Right;
            break;
        case '*':
            *Result = Left * Right;
            break;
        case '%':
            if (Right == 0)
            {
                return -1;
            }
            *Result = Left % Right;
            break;
        default:
            return -1;
    }
    return 1;
}

//Функция дешифровки
int DecodeResults(int results[], int count, int key, char text[])
{
    for (int i = 0; i < count; i++)
    {
        text[i] = (char)(results[i] - key);
    }
    text[count] = '\0';
    return 0;
}
